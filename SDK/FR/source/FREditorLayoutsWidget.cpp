#include "LibInfo.h"

#include <ADObjectSelectionManager.h>

#include "FREditorLayoutsWidget.h"

FREditorLayoutsWidget::FREditorLayoutsWidget( FRForm *pForm, QWidget *pParent )
    : QTreeWidget( pParent )
{
    // init columns
    QStringList listHeaders;
    listHeaders << tr("Class") << tr("Name") << tr("Code") << tr("Comment");
    setColumnCount( 4 );
    setHeaderLabels( listHeaders );

    // config
    setRootIsDecorated( true );
    setAllColumnsShowFocus( true );
    setSelectionMode( QAbstractItemView::SingleSelection );
    setContextMenuPolicy( Qt::CustomContextMenu );

    // load tree
    this->pForm = pForm; 
    QList<ADObject*> listLayouts = pForm->getObjects( QString(), QString(), "FRLayout" );
    for ( ADObject*p : listLayouts )
    {
        new FREditorLayoutsWidgetItem( (FRLayout*)p, this ); // navigate through the object hierarchy adding FREditorLayoutsWidgetItem for each
    }
    expandAll();

    // catch some signals of interest - mostly so we can redirect to item
    connect( this, SIGNAL(customContextMenuRequested(const QPoint &)), SLOT(slotContextMenu(const QPoint &)) );
    connect( this, SIGNAL(itemClicked(QTreeWidgetItem*,int)), SLOT(slotItemClicked(QTreeWidgetItem*,int)) );
    connect( this, SIGNAL(itemDoubleClicked(QTreeWidgetItem*,int)), SLOT(slotItemDoubleClicked(QTreeWidgetItem*,int)) );
//    connect( this, SIGNAL(itemChanged(QTreeWidgetItem*,int)), SLOT(slotItemChanged(QTreeWidgetItem*,int)) );

    // catch top level item objects being add/removed
    connect( pForm, SIGNAL(signalDeleted(ADObject*)), SLOT(slotChildDeleted(ADObject*)) );
    connect( pForm, SIGNAL(signalCreated(ADObject*)), SLOT(slotChildCreated(ADObject*)) );
    connect( pForm, SIGNAL(signalChildAdded(ADObject*)), SLOT(slotChildCreated(ADObject*)) );
    connect( pForm, SIGNAL(signalChildRemoved(ADObject*)), SLOT(slotChildDeleted(ADObject*)) );

    doLoadState();
}

FREditorLayoutsWidget::~FREditorLayoutsWidget()
{
    doSaveState();
}

void FREditorLayoutsWidget::doStartUncheckOthers( FREditorLayoutsWidgetItem *p )
{
    if ( isUncheckingOthers() ) return;
    pItem = p;
    for ( int n = 0; n < topLevelItemCount(); n++ )
    {
        FREditorLayoutsWidgetItem *pItemChild = (FREditorLayoutsWidgetItem *)topLevelItem( n );
        pItemChild->doUncheckOthers( p );
    }

    doStopUncheckOthers( p );
}

void FREditorLayoutsWidget::doStopUncheckOthers( FREditorLayoutsWidgetItem *p )
{
    Q_ASSERT( p == pItem );
    pItem = nullptr;
}

void FREditorLayoutsWidget::slotChildCreated( ADObject *pObject )
{
    if ( !pObject->inherits( "FRLayout" ) ) return;
    FREditorLayoutsWidgetItem *pItem = new FREditorLayoutsWidgetItem( (FRLayout *)pObject, this );
    setCurrentItem( pItem );
}

void FREditorLayoutsWidget::slotChildDeleted( ADObject *pObject )
{
    if ( !pObject->inherits( "FRLayout" ) ) return;
    FRLayout *pLayout = (FRLayout*)pObject;

    for ( int n = 0; n < topLevelItemCount(); n++ )
    {
        FREditorLayoutsWidgetItem *pItem = (FREditorLayoutsWidgetItem *)topLevelItem( n );
        if ( pLayout == pItem->getLayout() )
        { 
            takeTopLevelItem( n );
            delete pItem;
            break;
        }
    }
}

void FREditorLayoutsWidget::doSaveState()
{
    QString s = metaObject()->className();
    if ( !objectName().isEmpty() ) s = s + "/" + objectName();
    s += "/column";

    QSettings settings;
    settings.beginWriteArray( s );
    for ( int n = 0; n < columnCount(); n++ )
    {
        settings.setArrayIndex( n );
        settings.setValue( "w", columnWidth( n ) );
    }
    settings.endArray();
}

void FREditorLayoutsWidget::doLoadState()
{
    QString s = metaObject()->className();
    if ( !objectName().isEmpty() ) s = s + "/" + objectName();
    s += "/column";

    QSettings settings;
    int nSize = settings.beginReadArray( s );
    for ( int n = 0; n < nSize; n++ ) 
    {
        settings.setArrayIndex( n );
        setColumnWidth( n, settings.value( "w", QString::number( columnWidth( n ) ) ).toInt() );
    }
    settings.endArray();
}

// 
void FREditorLayoutsWidget::slotContextMenu( const QPoint &point )
{
    QTreeWidgetItem *plistviewitem = itemAt( point );
    if ( !plistviewitem )
        return;
 
    FREditorLayoutsWidgetItem *pcontroller = (FREditorLayoutsWidgetItem*)plistviewitem;
    pcontroller->doMenu( point );
}

void FREditorLayoutsWidget::slotItemClicked( QTreeWidgetItem *pItem, int nColumn )
{
    Q_UNUSED(nColumn);
    FREditorLayoutsWidgetItem *p = (FREditorLayoutsWidgetItem *)pItem;
    p->doClicked();
}

void FREditorLayoutsWidget::slotItemDoubleClicked( QTreeWidgetItem *pItem, int nColumn )
{
    Q_UNUSED(nColumn);
    FREditorLayoutsWidgetItem *p = (FREditorLayoutsWidgetItem *)pItem;
    p->doDoubleClicked();
}

/*****************************************************************************
 * FREditorLayoutsWidgetItem
 *****************************************************************************/
FREditorLayoutsWidgetItem::FREditorLayoutsWidgetItem( FRLayout *pLayout, FREditorLayoutsWidget * pParent )
    : QTreeWidgetItem( pParent )
{
    // checkable - treeWidget() will handle check/uncheck
    setFlags( flags() | Qt::ItemIsUserCheckable );
    setCheckState( 0, Qt::Unchecked );
    // load children
    doLoad( pLayout );
}

FREditorLayoutsWidgetItem::FREditorLayoutsWidgetItem( FRLayout *pLayout, FREditorLayoutsWidgetItem * pParent )
    : QTreeWidgetItem( pParent )
{
    // checkable - treeWidget() will handle check/uncheck
    setFlags( flags() | Qt::ItemIsUserCheckable );
    setCheckState( 0, Qt::Unchecked );
    // load children
    doLoad( pLayout );
}

FREditorLayoutsWidgetItem::~FREditorLayoutsWidgetItem()
{
}

/*!
 * \brief Intercepts setData to catch check state change.
 * 
 * Was doing this by catching itemChanged but itemChanged does not allow 'what' is being
 * changed to be determined (at least not as easy as this).
 * 
 * We want to uncheck others and handle call back to here (just do default) when that is done.
 * 
 * \author pharvey (2026-12-22)
 * 
 * \param nColumn 
 * \param nRole   
 * \param v       
 */
void FREditorLayoutsWidgetItem::setData( int nColumn, int nRole, const QVariant &v )
{
    // are we about to change check state?
    bool bCheckStateChanged = ( nColumn == 0 && nRole == Qt::CheckStateRole && checkState( nColumn ) != v.value<Qt::CheckState>() );
    // default - which, if value changed, will emit itemChanged
    QTreeWidgetItem::setData( nColumn, nRole, v );

    if ( bCheckStateChanged && pLayout ) 
    {
        // sync 
        pLayout->setTarget( checkState( 0 ) );
        // uncheck others - will be noop if already doing an uncheck others
        FREditorLayoutsWidget *pLayoutWidget = (FREditorLayoutsWidget*)treeWidget();
        pLayoutWidget->doStartUncheckOthers( this );
    }
}

void FREditorLayoutsWidgetItem::doMenu( const QPoint &point )
{
    Q_UNUSED( point );
/*
    QMenu *pMenu = pObject->getContextMenu( treeWidget() );
    if ( !pMenu ) return;

    pMenu->addAction( tr("Collapse All"), this, SLOT(slotCollapseAll()) );
    pMenu->addAction( tr("Expand All"), this, SLOT(slotExpandAll()) );

    pMenu->exec( treeWidget()->mapToGlobal( point ) );

    delete pMenu;
*/
}

void FREditorLayoutsWidgetItem::doClicked()
{
    // select and/or set focus
    ADObjectSelectionManager *p = pLayout->getSelectionManager();
    if ( p )
    { 
        p->doSelectNone();
        p->setSelected( pLayout );
    }
    pLayout->doGoTo();
}

void FREditorLayoutsWidgetItem::doDoubleClicked()
{
    pLayout->slotObjectDialog();
}

void FREditorLayoutsWidgetItem::slotChildCreated( ADObject *pObject )
{
    if ( !pObject->inherits( "FRLayout" ) ) return;
    FREditorLayoutsWidgetItem *pItem = new FREditorLayoutsWidgetItem( (FRLayout *)pObject, this );
    setExpanded( true );
    setSelected( false );
    treeWidget()->setCurrentItem( pItem );
}

void FREditorLayoutsWidgetItem::slotChildDeleted( ADObject *pObject )
{
    if ( !pObject->inherits( "FRLayout" ) ) return;
    FRLayout *pLayout = (FRLayout*)pObject;

    for ( int n = 0; n < childCount(); n++ )
    {
        FREditorLayoutsWidgetItem *pItem = (FREditorLayoutsWidgetItem *)child( n );
        if ( pLayout == pItem->getLayout() )
        { 
            removeChild( pItem );
            delete pItem;
            break;
        }
    }
}

void FREditorLayoutsWidgetItem::slotSelected( bool b )
{
    Q_UNUSED(b);
    setText( 0, QString( "%1 %2 " ).arg( pLayout->getFriendlyClassName() ).arg( b ? "+" : "" ) );
    setSelected( b );
//    setCheckState( 0, ( pLayout->isTarget() ? Qt::Checked : Qt::Unchecked ) );
}

void FREditorLayoutsWidgetItem::slotModified()
{
    setCheckState( 0, ( pLayout->isTarget() ? Qt::Checked : Qt::Unchecked ) );
    setIcon( 0, pLayout->getIcon() );
    setText( 0, QString( "%1 %2 " ).arg( pLayout->getFriendlyClassName() ).arg( pLayout->isSelected() ? "+" : "" ) );
    setText( 1, pLayout->getName() );
    setText( 2, pLayout->getCode() );
    setText( 3, pLayout->getComment() );
}

void FREditorLayoutsWidgetItem::doLoad( FRLayout *pLayout )
{
    this->pLayout = pLayout;

    setChildIndicatorPolicy( QTreeWidgetItem::DontShowIndicatorWhenChildless );

    setIcon( 0, pLayout->getIcon() );
    setText( 0, QString( "%1 %2 " ).arg( pLayout->getFriendlyClassName() ).arg( pLayout->isSelected() ? "+" : "" ) );
    setText( 1, pLayout->getName() );
    setText( 2, pLayout->getCode() );
    setText( 3, pLayout->getComment() );

    doConnect();

    // now do the children
    QList<ADObject*> listLayouts = pLayout->getObjects( QString(), QString(), "FRLayout" );
    for ( ADObject *pObject : listLayouts )
    {
        new FREditorLayoutsWidgetItem( (FRLayout*)pObject, this ); // navigate through the object hierarchy adding FREditorLayoutsWidgetItem for each
    }
}

void FREditorLayoutsWidgetItem::doConnect()
{
    connect( pLayout, SIGNAL(signalSelected(bool)), this, SLOT(slotSelected(bool)) );
    connect( pLayout, SIGNAL(signalModified()), this, SLOT(slotModified()) );
    connect( pLayout, SIGNAL(signalDeleted(ADObject*)), this, SLOT(slotChildDeleted(ADObject*)) );
    connect( pLayout, SIGNAL(signalCreated(ADObject*)), this, SLOT(slotChildCreated(ADObject*)) );

    connect( pLayout, SIGNAL(signalChildAdded(ADObject*)), this, SLOT(slotChildCreated(ADObject*)) );
    connect( pLayout, SIGNAL(signalChildRemoved(ADObject*)), this, SLOT(slotChildDeleted(ADObject*)) );
}

void FREditorLayoutsWidgetItem::doDisconnect()
{
    disconnect( pLayout, SIGNAL(signalSelected(bool)), this, SLOT(slotSelected(bool)) );
    disconnect( pLayout, SIGNAL(signalModified()), this, SLOT(slotModified()) );
    disconnect( pLayout, SIGNAL(signalDeleted(ADObject*)), this, SLOT(slotChildDeleted(ADObject*)) );
    disconnect( pLayout, SIGNAL(signalCreated(ADObject*)), this, SLOT(slotChildCreated(ADObject*)) );

    disconnect( pLayout, SIGNAL(signalChildAdded(ADObject*)), this, SLOT(slotChildCreated(ADObject*)) );
    disconnect( pLayout, SIGNAL(signalChildRemoved(ADObject*)), this, SLOT(slotChildDeleted(ADObject*)) );
}

void FREditorLayoutsWidgetItem::doUncheckOthers( FREditorLayoutsWidgetItem *pItem )
{
    // do self
    if ( pItem != this && checkState( 0 )  )
    {
        setCheckState( 0, Qt::Unchecked );
        getLayout()->setTarget( false );
        // keep going as number is tiny so only a benefit
    }
    // do our children
    for ( int n = 0; n < childCount(); n++ )
    {
        FREditorLayoutsWidgetItem *pItemChild = (FREditorLayoutsWidgetItem*)child( n );
        pItemChild->doUncheckOthers( pItem );
    }
}


