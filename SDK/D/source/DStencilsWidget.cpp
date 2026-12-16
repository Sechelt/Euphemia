#include "LibInfo.h"
#include "DStencilsWidget.h"

#include "DFile.h"
#include "DStencils.h"
#include "DStencil.h"
#include "DStencilItem.h"

/**********************************************************************************
 * DStencilItemWidget
 **********************************************************************************/
DStencilItemWidget::DStencilItemWidget( QWidget *pWidget, DStencilItem *p )
: WIconWidget( p->getName(), p->getIcon().scaled( QSize( 48, 48 ) ), pWidget )
{
    pStencilItem = p;
    connect( pStencilItem, SIGNAL(signalModified()), SLOT(slotModified()) );
}

DStencilItemWidget::~DStencilItemWidget()
{
}

void DStencilItemWidget::slotModified()
{
    pLabelIcon->setPixmap( pStencilItem->getIcon().scaled( QSize( 48, 48 ) ) );
    pLabelText->setText( pStencilItem->getName() );
}

void DStencilItemWidget::mousePressEvent( QMouseEvent *pMouseEvent )
{
    if ( pMouseEvent->button() == Qt::LeftButton )
    {
        // initiate drag...
        if ( pStencilItem->inherits( "DStencilItemBitmap" ) )
        {
            DStencilItemBitmap *p = (DStencilItemBitmap*)pStencilItem;
            // create png mime
            QByteArray  byteArray;
            QBuffer     buffer( &byteArray );
            buffer.open( QIODevice::WriteOnly );
            p->getPixmap().save( &buffer, "PNG" );

            QMimeData *pMime = new QMimeData();
            pMime->setData( "image/png", byteArray );        
            // create drag
            QDrag *pDrag = new QDrag( this );
            pDrag->setPixmap( p->getPixmap() );
            pDrag->setMimeData( pMime );
            pDrag->exec( Qt::CopyAction, Qt::CopyAction );
            return;
        }

        if ( pStencilItem->inherits( "DStencilItemSvg" ) )
        {
            DStencilItemSvg *p = (DStencilItemSvg*)pStencilItem;
            // create svg mime
            QMimeData *pMime = new QMimeData();
            pMime->setData( "image/svg+xml", p->getVector() );        
            // create drag
            QDrag *pDrag = new QDrag( this );
            pDrag->setPixmap( p->getIcon() );
            pDrag->setMimeData( pMime );
            pDrag->exec( Qt::CopyAction, Qt::CopyAction );
            return;
        }
    }

    QWidget::mousePressEvent( pMouseEvent );
}

/**********************************************************************************
 * DStencilWidget
 **********************************************************************************/
DStencilWidget::DStencilWidget( QWidget *pWidget, DStencil *p )
: QWidget( pWidget )
{
    Q_ASSERT( p );

    // setStyleSheet( "background-color: lightblue" );
    pLayout = new WIconLayout( this );

    pStencil = nullptr;
    doLoad( p );
}

void DStencilWidget::slotChildCreated( ADObject *p )
{
    if ( !p->inherits( "DStencilItem" ) ) return;
    DStencilItemWidget *pStencilItemWidget = new DStencilItemWidget( this, (DStencilItem*)p );
    listStencilItemWidgets.append( pStencilItemWidget );
    pLayout->addWidget( pStencilItemWidget );
}

void DStencilWidget::slotChildDeleted( ADObject *p )
{
    for ( int n = 0; n < listStencilItemWidgets.count(); n++ )
    {
        if ( listStencilItemWidgets.at( n )->getStencilItem() == p )
        {
            delete listStencilItemWidgets.takeAt( n );
            return;
        }
    }
}

void DStencilWidget::doConnect( DStencil *pObject )
{
    connect( pObject, SIGNAL(signalModified()), this, SLOT(slotModified()) );
    // create/delete DStencil
    connect( pObject, SIGNAL(signalDeleted(ADObject*)), this, SLOT(slotChildDeleted(ADObject*)) );
    connect( pObject, SIGNAL(signalCreated(ADObject*)), this, SLOT(slotChildCreated(ADObject*)) );
    // reparenting DStencil
    connect( pObject, SIGNAL(signalChildAdded(ADObject*)), this, SLOT(slotChildCreated(ADObject*)) );
    connect( pObject, SIGNAL(signalChildRemoved(ADObject*)), this, SLOT(slotChildDeleted(ADObject*)) );
}

void DStencilWidget::doDisconnect( DStencil *pObject )
{
    disconnect( pObject, SIGNAL(signalModified()), this, SLOT(slotModified()) );
    //
    disconnect( pObject, SIGNAL(signalDeleted(ADObject*)), this, SLOT(slotChildDeleted(ADObject*)) );
    disconnect( pObject, SIGNAL(signalCreated(ADObject*)), this, SLOT(slotChildCreated(ADObject*)) );
    //
    disconnect( pObject, SIGNAL(signalChildAdded(ADObject*)), this, SLOT(slotChildCreated(ADObject*)) );
    disconnect( pObject, SIGNAL(signalChildRemoved(ADObject*)), this, SLOT(slotChildDeleted(ADObject*)) );
}

void DStencilWidget::doLoad( DStencil *p )
{
    if ( pStencil ) doClear();
    if ( !p ) return;
    pStencil = p;

    QList<ADObject*> listStencilItems = pStencil->getObjects( QString(), QString(), "DStencilItem" );
    ADObject *pObject;
    foreach( pObject, listStencilItems )
    {
        DStencilItemWidget *pStencilItemWidget = new DStencilItemWidget( this, (DStencilItem*)pObject );
        listStencilItemWidgets.append( pStencilItemWidget );
        pLayout->addWidget( pStencilItemWidget );
    }

    // we want to know when a DStencilItem is created/delete
    connect( pStencil, SIGNAL(signalCreated(ADObject*)), this, SLOT(slotChildCreated(ADObject*)) );
    connect( pStencil, SIGNAL(signalDeleted(ADObject*)), this, SLOT(slotChildDeleted(ADObject*)) );
}

void DStencilWidget::doClear()
{
    if ( !pStencil ) return;
    qDeleteAll( listStencilItemWidgets );
    pStencil = nullptr;
}

/**********************************************************************************
 * DStencilsWidget
 **********************************************************************************/
DStencilsWidget::DStencilsWidget( QWidget *pWidget )
    : WStackedWidget( pWidget )
{
}

void DStencilsWidget::setRoot( DFile *p )
{
    if ( pRoot ) doClear();
    if ( !p ) return;
    doLoad( p );
}

void DStencilsWidget::slotCreatedStencils( ADObject *p )
{
    if ( p->inherits( "DStencils" ) ) return doCreatedStencils( p );
}

void DStencilsWidget::slotDeletedStencils( ADObject *p )
{
    if ( p->inherits( "DStencils" ) ) return doDeletedStencils( p );
}

void DStencilsWidget::slotCreatedStencil( ADObject *p )
{
    if ( p->inherits( "DStencil" ) ) return doCreatedStencil( p );
}

void DStencilsWidget::slotDeletedStencil( ADObject *p )
{
    if ( p->inherits( "DStencil" ) ) return doDeletedStencil( p );
}

/*!
 * \brief Update stencil name in combo box when DStencil is modified.
 *  
 * We maintain a combobox with the stencil names. 
 * Update name when stencil is modified.
 *  
 * \author pharvey (5/7/20)
 * 
 * \param p 
 */
void DStencilsWidget::slotModifiedStencil( ADObject *p )
{
    Q_ASSERT( pRoot );
    Q_ASSERT( pStencils );

    if ( !p->inherits( "DStencil" ) ) return;

    int nIndex = indexOf( p );
    if ( nIndex < 0 ) return;

    setName( nIndex, p->getName() );
}

void DStencilsWidget::doConnectRoot( DFile *pObject )
{
    // create/delete DStencils
    connect( pObject, SIGNAL(signalCreated(ADObject*)), this, SLOT(slotCreatedStencils(ADObject*)) );
    connect( pObject, SIGNAL(signalDeleted(ADObject*)), this, SLOT(slotDeletedStencils(ADObject*)) );
    // reparenting DStencils
    connect( pObject, SIGNAL(signalChildAdded(ADObject*)), this, SLOT(slotCreatedStencils(ADObject*)) );
    connect( pObject, SIGNAL(signalChildRemoved(ADObject*)), this, SLOT(slotDeletedStencils(ADObject*)) );
    //
    pRoot = pObject;
}

void DStencilsWidget::doDisconnectRoot()
{
    //
    disconnect( pRoot, SIGNAL(signalCreated(ADObject*)), this, SLOT(slotCreatedStencils(ADObject*)) );
    disconnect( pRoot, SIGNAL(signalDeleted(ADObject*)), this, SLOT(slotDeletedStencils(ADObject*)) );
    //
    disconnect( pRoot, SIGNAL(signalChildAdded(ADObject*)), this, SLOT(slotDeletedStencils(ADObject*)) );
    disconnect( pRoot, SIGNAL(signalChildRemoved(ADObject*)), this, SLOT(slotDeletedStencils(ADObject*)) );
    //
    pRoot = nullptr;
}

void DStencilsWidget::doConnectStencils( DStencils *pObject )
{
    connect( pObject, SIGNAL(signalModified(ADObject*)), this, SLOT(slotModifiedStencil(ADObject*)) );
    // create/delete DStencil
    connect( pObject, SIGNAL(signalCreated(ADObject*)), this, SLOT(slotCreatedStencil(ADObject*)) );
    connect( pObject, SIGNAL(signalDeleted(ADObject*)), this, SLOT(slotDeletedStencil(ADObject*)) );
    // reparenting DStencil
    connect( pObject, SIGNAL(signalChildAdded(ADObject*)), this, SLOT(slotCreatedStencil(ADObject*)) );
    connect( pObject, SIGNAL(signalChildRemoved(ADObject*)), this, SLOT(slotDeletedStencil(ADObject*)) );
    //
    pStencils = pObject;
}

void DStencilsWidget::doDisconnectStencils()
{
    disconnect( pStencils, SIGNAL(signalModified(ADObject*)), this, SLOT(slotModifiedStencil(ADObject*)) );
    //
    disconnect( pStencils, SIGNAL(signalCreated(ADObject*)), this, SLOT(slotCreatedStencil(ADObject*)) );
    disconnect( pStencils, SIGNAL(signalDeleted(ADObject*)), this, SLOT(slotDeletedStencil(ADObject*)) );
    //
    disconnect( pStencils, SIGNAL(signalChildAdded(ADObject*)), this, SLOT(slotCreatedStencil(ADObject*)) );
    disconnect( pStencils, SIGNAL(signalChildRemoved(ADObject*)), this, SLOT(slotDeletedStencil(ADObject*)) );

    pStencils = nullptr;
}

void DStencilsWidget::doLoad( DFile *p )
{
    Q_ASSERT( !pRoot );
    Q_ASSERT( p );

    doConnectRoot( p );

    // scan root looking for 0-1 DStencils
    QList<ADObject*> listChildren = p->getObjects();
    for ( ADObject *pChild : listChildren )
    {
        if ( pChild->inherits( "DStencils" ) )
        {
            doConnectStencils( (DStencils*)pChild );
            break;
        }
    }

    if ( !pStencils ) return;

    // scan stencils looking for 0-n DStencil
    listChildren = pStencils->getObjects();
    for ( ADObject *pChild : listChildren )
    {
        if ( pChild->inherits( "DStencil" ) )
        {
            doCreatedStencil( pChild );
        }
    }
}

void DStencilsWidget::doClear()
{
    Q_ASSERT( pRoot );
    if ( pRoot ) doDisconnectRoot();
    if ( pStencils ) doDisconnectStencils();
    WStackedWidget::doClear();
}

void DStencilsWidget::doCreatedStencils( ADObject *p )
{
    // sanity checks
    Q_ASSERT( pRoot );
    Q_ASSERT( !pStencils ); // we only allow 0-1

    //
    doConnectStencils( (DStencils*)p );
}

void DStencilsWidget::doDeletedStencils( ADObject *p )
{
    // sanity checks
    Q_ASSERT( pRoot );
    Q_ASSERT( pStencils );  // we only allow 0-1
    Q_ASSERT( p == pStencils );
//    Q_ASSERT( !count() );

    // get rid of all DStencil widgets
    // leave pRoot alone
    doDisconnectStencils();
    WStackedWidget::doClear();
}

void DStencilsWidget::doCreatedStencil( ADObject *p )
{
    // sanity checks
    Q_ASSERT( pRoot );
    Q_ASSERT( pStencils );

    addWidget( p->getName(), new DStencilWidget( this, (DStencil*)p ) );
}

void DStencilsWidget::doDeletedStencil( ADObject *p )
{
    // sanity checks
    Q_ASSERT( pRoot );
    Q_ASSERT( pStencils );

    int nIndex = indexOf( p );
    Q_ASSERT( nIndex >= 0 );

    removeWidget( nIndex );
}

int DStencilsWidget::indexOf( ADObject *p )
{
    for ( int n = 0; n < count(); n++ )
    {
        DStencilWidget *pWidget = (DStencilWidget*)widget( n );
        if ( pWidget->getStencil() == p ) return n;
    }
    return -1;
}

