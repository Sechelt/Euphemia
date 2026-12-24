#include "LibInfo.h"
#include "AWTreeWidget.h"

#include <ADObjectSelectionManager.h>

#include "AWFile.h"
#include "AWQuery.h"

/*****************************************************************************
 * AWTreeWidget
 *****************************************************************************/

/*!
 * \brief A tree widget for browsing AppData.
 * 
 * \author pharvey (11/30/19)
 * 
 * \param pParent 
 */
AWTreeWidget::AWTreeWidget( QWidget *pParent )
    : QTreeWidget( pParent )
{
    pRoot = nullptr;
    QStringList listHeaders;
    listHeaders << tr("Name") << tr("Value") << tr("Comment");
    setRootIsDecorated( true );
    setColumnCount( 3 );
    setHeaderLabels( listHeaders );
    setAllColumnsShowFocus( true );
    setSelectionMode( QAbstractItemView::SingleSelection );

    // we want to be able to drag our items
    setDragEnabled( true );
    // we want drop events
    setAcceptDrops( true );
    // probably not useful as we will do our own move
    setDropIndicatorShown( true );
    // allow dragdrop internal and external to this widget
    setDragDropMode( QAbstractItemView::DragDrop );

    setContextMenuPolicy( Qt::CustomContextMenu );
    connect( this, SIGNAL(customContextMenuRequested(const QPoint &)), SLOT(slotContextMenu(const QPoint &)) );
    connect( this, SIGNAL(itemClicked(QTreeWidgetItem*,int)), SLOT(slotItemClicked(QTreeWidgetItem*,int)) );
    connect( this, SIGNAL(itemDoubleClicked(QTreeWidgetItem*,int)), SLOT(slotItemDoubleClicked(QTreeWidgetItem*,int)) );

    doLoadState();
}

AWTreeWidget::~AWTreeWidget()
{
    doSaveState();
}

void AWTreeWidget::setRoot( AWObject *pObject )
{
    if ( pRoot )
    {
        clear();
        pRoot = nullptr; 
    }

    if ( pObject )
    {
        pRoot = pObject;
        new AWTreeWidgetObject( pObject, this ); // navigate through the object hierarchy adding AWTreeWidgetItem for each
    }
}

void AWTreeWidget::doSaveState()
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

void AWTreeWidget::doLoadState()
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


QStringList AWTreeWidget::mimeTypes() const
{
    QStringList types = QTreeWidget::mimeTypes();
    types << "application/vnd.CBD.AWTreeWidgetObject"; // add our mime type and any external that we understand
    return types;
}

/*!
 * \brief Allow a tree widget item to be dragged.
 * 
 * We want our own mime type that can work for dropping on this widget and can be dropped on a diagram.
 * The data is a pointer to the AWTreeWidgetObject being dragged.
 * This can be used to Adopt or AdoptCopy the object.
 * 
 * \author pharvey (2026-12-10)
 * 
 * \param n      
 */
void AWTreeWidget::startDrag( Qt::DropActions n )
{
    // we can only drag one item so take first
    QTreeWidgetItem *p = currentItem();
    if ( !p ) return;
    // item - being dragged
    //      - recipient can use item->getObject() to get associated AWObject (null would be an error)
    //      - recipient can use item->parent() to get parent item (which can be null)
    //      - recipient can use item->treeWidget() for more
    AWTreeWidgetItem *pItem = (AWTreeWidgetItem*)p;
    if ( !pItem->getObject() ) return; // folder?

    // mime data will be pItem (pointer)
    // could have found a way to use objects OID but this is efficient - if not as safe
    QMimeData *pMime = new QMimeData();
    QByteArray ba;
    ba.append( reinterpret_cast<const char*>(&pItem), sizeof(pItem) );
    pMime->setData( "application/vnd.CBD.AWTreeWidgetObject", ba );        

    QDrag *drag = new QDrag( this );
    drag->setPixmap( pItem->icon( 0 ).pixmap( QSize(32, 32) ) );
    drag->setMimeData( pMime );
    drag->exec( n, Qt::CopyAction );

    // this prevents (most of) the selection confusion when a diagram drag/dropped
    // setCurrentItem( p );
}

void AWTreeWidget::dragMoveEvent( QDragMoveEvent *pEvent )
{
    // show no drop cursor?
    if ( !canDrop( pEvent->position().toPoint(), pEvent->mimeData(), pEvent->proposedAction() ) ) pEvent->ignore();
    // highlight current drop target
    QTreeWidget::dragMoveEvent( pEvent );
}


void AWTreeWidget::dropEvent( QDropEvent *pEvent )
{
    // ignore?
    if ( !canDrop( pEvent->position().toPoint(), pEvent->mimeData(), pEvent->proposedAction() ) ) 
    {
        pEvent->ignore();
        QMessageBox::information( this, tr("Drop..."), tr("The drop target object factory does not support the class.") );
        return;
    }

    // move?
    // we have been validated in canDrop so reduce code a bit
    AWTreeWidgetItem *pItemDest = (AWTreeWidgetItem*)itemAt( pEvent->position().toPoint() );
    AWObject *pObjectDest = pItemDest->getObject();

    // unpack mime data
    QByteArray ba = pEvent->mimeData()->data( "application/vnd.CBD.AWTreeWidgetObject" );
    AWTreeWidgetObject *pItem = nullptr;
    std::memcpy(&pItem, ba.constData(), sizeof(pItem));
    AWObject *pObject = pItem->getObject();

    // process proposed action
    Qt::DropAction nAction = pEvent->proposedAction();
    if ( nAction == Qt::CopyAction )
    {
        if ( !pObjectDest->canAdoptCopy( pObject ) ) 
        {
            pObject->doMessageBox( "INFO", tr("Drop..."), tr("Destination refused.") );
            return;
        }
        // do it
        pObjectDest->doAdoptCopy( pObject );
        return;
    }

    if ( nAction == Qt::MoveAction )
    {
        if ( !pObjectDest->canAdopt( pObject ) )
        {
            pObject->doMessageBox( "INFO", tr("Drop..."), tr("Destination refused.") );
            return;
        }

        AWTreeWidgetObject *pItemParentOrignal  = (AWTreeWidgetObject*)pItem->QTreeWidgetItem::parent();
        Q_ASSERT( pItemParentOrignal );

        // do it
        // reparent object
        pItemParentOrignal->doDisconnect();
        pItem->doDisconnect();
        pObjectDest->doAdopt( pObject );
        pItem->doConnect();
        pItemParentOrignal->doConnect();

        // reparent item
        // - QTreeWidget (with current config of DragDrop) seems to act like a copy even though we are processing a MoveAction 
        // - it also collapses new parent - which is annoying
        pItemParentOrignal->removeChild( pItem );
        // pItemDest->addChild( pItem );
        return;
    }
    pObject->doMessageBox( "ERROR", tr("Drop..."), tr("Unsupported drop action.") );
}


bool AWTreeWidget::canDrop( const QPoint &point, const QMimeData *pMimeData, Qt::DropAction nProposedAction )
{
    if ( !pMimeData->hasFormat( "application/vnd.CBD.AWTreeWidgetObject" ) ) return false;
    // check if drop here is ok and if so...
    QTreeWidgetItem *p = itemAt( point );
    if ( !p ) return false;
    AWTreeWidgetItem *pItemDest = (AWTreeWidgetItem*)p;
    AWObject *pObjectDest = pItemDest->getObject();
    if ( !pObjectDest ) return false; // folder??

    // unpack mime data
    QByteArray ba = pMimeData->data( "application/vnd.CBD.AWTreeWidgetObject" );
    AWTreeWidgetItem *pItem = nullptr;
    if ( ba.size() >= static_cast<qsizetype>(sizeof(pItem))) 
    {
        std::memcpy( &pItem, ba.constData(), sizeof(pItem) );
    }
    Q_ASSERT( pItem );
    Q_ASSERT( pItem->getObject() );


    // can not drop on self
    if ( pItemDest == pItem ) return false;

    // can not drop on the same parent
    // - we never drag root so we always have a parent
    AWTreeWidgetObject *pItemParent  = (AWTreeWidgetObject*)pItem->QTreeWidgetItem::parent();
    Q_ASSERT( pItemParent );
    if ( pItemDest == pItemParent ) return false;

    // process proposed action
    if ( nProposedAction == Qt::CopyAction )
        return pObjectDest->canAdoptCopy( pItem->getObject() );

    if ( nProposedAction == Qt::MoveAction )
        return pObjectDest->canAdopt( pItem->getObject() );

    return false;
}

// 
void AWTreeWidget::slotContextMenu( const QPoint &point )
{
    QTreeWidgetItem *plistviewitem = itemAt( point );
    if ( !plistviewitem )
        return;
 
    AWTreeWidgetItem *pcontroller = (AWTreeWidgetItem*)plistviewitem;
    pcontroller->doMenu( point );
}

void AWTreeWidget::slotItemClicked( QTreeWidgetItem *pItem, int nColumn )
{
    Q_UNUSED(nColumn);
    AWTreeWidgetItem *p = (AWTreeWidgetItem *)pItem;
    p->doClicked();
}

void AWTreeWidget::slotItemDoubleClicked( QTreeWidgetItem *pItem, int nColumn )
{
    Q_UNUSED(nColumn);
    // default behaviour if item has children
    if ( pItem->childCount() > 0 ) return;
    // invoke an editor when no children
    AWTreeWidgetItem *p = (AWTreeWidgetItem *)pItem;
    p->doDoubleClicked();
}

/*****************************************************************************
 * AWTreeWidgetItem
 *****************************************************************************/
AWTreeWidgetItem::AWTreeWidgetItem( AWTreeWidget * pParent )
    : QTreeWidgetItem( pParent )
{
}

AWTreeWidgetItem::AWTreeWidgetItem( AWTreeWidgetItem * pParent )
    : QTreeWidgetItem( pParent )
{
}

void AWTreeWidgetItem::slotCollapseAll()
{
    for ( int i = 0; i < childCount(); ++i ) 
    {
        ((AWTreeWidgetItem*)child( i ))->slotCollapseAll();
    }
    setExpanded( false );
}

void AWTreeWidgetItem::slotExpandAll()
{
    for ( int i = 0; i < childCount(); ++i ) 
    {
        ((AWTreeWidgetItem*)child( i ))->slotExpandAll();
    }
    setExpanded( true );
}

/*****************************************************************************
 * AWTreeWidgetObject
 *****************************************************************************/

/*! 
 * \class AWTreeWidgetItem 
 * \brief An AWTreeWidget item.
 * 
 * \author pharvey (11/30/19)
 * 
 * \param pObject 
 * \param pParent 
 */
AWTreeWidgetObject::AWTreeWidgetObject( AWObject *pObject, AWTreeWidget *pParent )
    : AWTreeWidgetItem( pParent )
{
    doInit( pObject );
}

AWTreeWidgetObject::AWTreeWidgetObject( AWObject *pObject, AWTreeWidgetItem *pParent )
    : AWTreeWidgetItem( pParent )
{
    doInit( pObject );
}

AWTreeWidgetObject::~AWTreeWidgetObject()
{
}

void AWTreeWidgetObject::doMenu( const QPoint &point )
{
    QMenu *pMenu = pObject->getContextMenu( treeWidget() );
    if ( !pMenu ) return;

    pMenu->addAction( tr("Collapse All"), this, SLOT(slotCollapseAll()) );
    pMenu->addAction( tr("Expand All"), this, SLOT(slotExpandAll()) );

    pMenu->exec( treeWidget()->mapToGlobal( point ) );

    delete pMenu;
}

void AWTreeWidgetObject::doClicked()
{
    // select and/or set focus
    if ( pObject->isSelectable() )
    {
        ADObjectSelectionManager *p = pObject->getSelectionManager();
        if ( p )
        { 
            p->doSelectNone();
            p->setSelected( pObject );
        }
    }
    pObject->doGoTo();
}

void AWTreeWidgetObject::doDoubleClicked()
{
    // default is to expand - thats ok
    if ( childCount() > 0 ) return;
    // handle load on demand
    if ( pObject->canLoadChildren() ) 
    {
        pObject->doLoadChildren();
        // unfortunately we do not expand until we get another double click despite our effort here
        /* if ( childCount() > 0 ) */ treeWidget()->expandItem( this ); 
        return;
    }
    // no children - then invoke an editor
    if ( pObject->canCreateEditor() )
    {
        pObject->slotOpenEditor();
        return;
    }
    // all others - object dialog
    pObject->slotObjectDialog();
}

void AWTreeWidgetObject::slotChildCreated( ADObject *pObject )
{
    AWTreeWidgetObject *p = getNewChild( (AWObject*)pObject );
    setExpanded( false ); // much faster load from file when this is false
    setSelected( false );
    treeWidget()->setCurrentItem( p );
}

void AWTreeWidgetObject::slotChildDeleted( ADObject *p )
{
    AWObject *pObject = (AWObject*)p;

    if ( pObject->getFolder().isEmpty() )
    { 
        for ( int n = 0; n < childCount(); n++ )
        {
            AWTreeWidgetObject *pItem = (AWTreeWidgetObject *)child( n );
            if ( pObject == pItem->getObject() )
            { 
                removeChild( pItem );
                delete pItem;
                break;
            }
        }
    }
    else
    {
        AWTreeWidgetFolder *pFolder = getFolder( pObject );
        for ( int n = 0; n < pFolder->childCount(); n++ )
        {
            AWTreeWidgetObject *pItem = (AWTreeWidgetObject *)pFolder->child( n );
            if ( pObject == pItem->getObject() )
            { 
                pFolder->removeChild( pItem );
                delete pItem;
                break;
            }
        }

        if ( pFolder->childCount() < 1 )
        { 
            removeChild( pFolder );
            delete pFolder;
        }
    }
}

void AWTreeWidgetObject::slotSelected( bool b )
{
    Q_UNUSED(b);
    setText( 0, getNamePrefix() + pObject->getName() );
    setIcon( 0, pObject->getIcon( isExpanded() ? AWObject::nIconRoleExpanded : AWObject::nIconRoleCollapsed ) );
    QString stringCode = pObject->getCode();
    if ( stringCode.isEmpty() ) stringCode = QString("%1").arg( pObject->getOID() );
    setText( 1, stringCode );
    setText( 2, pObject->getComment() );
    setSelected( b );
}

void AWTreeWidgetObject::slotModified()
{
    if ( pObject->inherits( "AWFile" ) )
    {
        AWFile *pFile = (AWFile*)pObject;
        QFileInfo FileInfo( pFile->getFileName() ); 
        setIcon( 0, pObject->getIcon( isExpanded() ? AWObject::nIconRoleExpanded : AWObject::nIconRoleCollapsed ) );
        setText( 0, getNamePrefix() + FileInfo.baseName() );
        QString stringCode = pObject->getCode();
        if ( stringCode.isEmpty() ) stringCode = QString("%1").arg( pObject->getOID() );
        setText( 1, stringCode );
        setText( 2, pFile->getFileName() );
        return;
    }

    setIcon( 0, pObject->getIcon( isExpanded() ? AWObject::nIconRoleExpanded : AWObject::nIconRoleCollapsed ) );
    setText( 0, getNamePrefix() + pObject->getName() );
    QString stringCode = pObject->getCode();
    if ( stringCode.isEmpty() ) stringCode = QString("%1").arg( pObject->getOID() );
    setText( 1, stringCode );
    setText( 2, pObject->getComment() );
}

void AWTreeWidgetObject::slotState()
{
    setIcon( 0, pObject->getIcon( isExpanded() ? AWObject::nIconRoleExpanded : AWObject::nIconRoleCollapsed ) );
}

QString AWTreeWidgetObject::getNamePrefix()
{
    QString s;

    if ( pObject->isModified() ) s += "*";
    if ( pObject->isSelected() ) s += "+";
    if ( !s.isEmpty() ) s += " ";

    return s;
}

void AWTreeWidgetObject::doInit( AWObject *pObject )
{
    this->pObject = pObject;

//    setFlags( flags() | Qt::ItemIsDragEnabled );

    // indicator is needed to do load ondemand in some cases
//    if ( pObject->canLoadChildren() ) 
//        setChildIndicatorPolicy( QTreeWidgetItem::ShowIndicator );
//    else
        setChildIndicatorPolicy( QTreeWidgetItem::DontShowIndicatorWhenChildless );

    setIcon( 0, pObject->getIcon( isExpanded() ? AWObject::nIconRoleExpanded : AWObject::nIconRoleCollapsed ) );
    setText( 0, getNamePrefix() + pObject->getName() );
    QString stringCode = pObject->getCode();
    if ( stringCode.isEmpty() ) stringCode = QString("%1").arg( pObject->getOID() );
    setText( 1, stringCode );
    setText( 2, pObject->getComment() );

    slotModified();

    doConnect();

    // now do the children
    QList<ADObject*> listChildren = pObject->getObjects();
    ADObject *pChild;
    foreach( pChild, listChildren )
    {
        Q_ASSERT(pChild->inherits( "AWObject" ));
        getNewChild( (AWObject*)pChild ); 
    }
}

void AWTreeWidgetObject::doConnect()
{
    connect( pObject, SIGNAL(signalSelected(bool)), this, SLOT(slotSelected(bool)) );
    connect( pObject, SIGNAL(signalModified()), this, SLOT(slotModified()) );
    connect( pObject, SIGNAL(signalState()), this, SLOT(slotState()) );
    connect( pObject, SIGNAL(signalDeleted(ADObject*)), this, SLOT(slotChildDeleted(ADObject*)) );
    connect( pObject, SIGNAL(signalCreated(ADObject*)), this, SLOT(slotChildCreated(ADObject*)) );

    connect( pObject, SIGNAL(signalChildAdded(ADObject*)), this, SLOT(slotChildCreated(ADObject*)) );
    connect( pObject, SIGNAL(signalChildRemoved(ADObject*)), this, SLOT(slotChildDeleted(ADObject*)) );
}

void AWTreeWidgetObject::doDisconnect()
{
    disconnect( pObject, SIGNAL(signalSelected(bool)), this, SLOT(slotSelected(bool)) );
    disconnect( pObject, SIGNAL(signalModified()), this, SLOT(slotModified()) );
    disconnect( pObject, SIGNAL(signalState()), this, SLOT(slotState()) );
    disconnect( pObject, SIGNAL(signalDeleted(ADObject*)), this, SLOT(slotChildDeleted(ADObject*)) );
    disconnect( pObject, SIGNAL(signalCreated(ADObject*)), this, SLOT(slotChildCreated(ADObject*)) );

    disconnect( pObject, SIGNAL(signalChildAdded(ADObject*)), this, SLOT(slotChildCreated(ADObject*)) );
    disconnect( pObject, SIGNAL(signalChildRemoved(ADObject*)), this, SLOT(slotChildDeleted(ADObject*)) );
}

AWTreeWidgetObject *AWTreeWidgetObject::getNewChild( AWObject *pObject )
{
    if ( pObject->getFolder().isEmpty() )
        return new AWTreeWidgetObject( pObject, this );
    else
        return new AWTreeWidgetObject( pObject, getFolder( pObject ) );
}

AWTreeWidgetFolder *AWTreeWidgetObject::getFolder( AWObject *pObject )
{
    // find it
    for ( int n = 0; n < childCount(); n++ )
    {
        AWTreeWidgetItem *p = (AWTreeWidgetItem*)child( n );

        if ( p->inherits( "AWTreeWidgetFolder" ) )
        { 
            AWTreeWidgetFolder *pFolder = (AWTreeWidgetFolder*)p;
            if ( pFolder->getText() == pObject->getFolder() ) return pFolder;
        }
    }
    // not found so create
    return new AWTreeWidgetFolder( this, pObject->getIcon( isExpanded() ? AWObject::nIconRoleExpanded : AWObject::nIconRoleCollapsed ), pObject->getFolder() );
}

/*****************************************************************************
 * AWTreeWidgetFolder
 *****************************************************************************/
AWTreeWidgetFolder::AWTreeWidgetFolder( AWTreeWidgetObject *pParent, const QIcon &icon, const QString &s )
    : AWTreeWidgetItem( pParent )
{
    setIcon( 0, icon );
    setText( 0, s );
    // we are never load on demand
    setChildIndicatorPolicy( QTreeWidgetItem::DontShowIndicatorWhenChildless );
}

void AWTreeWidgetFolder::doMenu( const QPoint &point )
{
    // get object icon from first child
    AWTreeWidgetObject *pItemChild = (AWTreeWidgetObject*)child( 0 );
    Q_ASSERT( pItemChild ); // we only exist if there are children
    // create menu with just one action - "New"
    QMenu *pMenu = new QMenu( treeWidget() );
    pMenu->addAction( pItemChild->getObject()->getIcon(), tr("New"), this, SLOT(slotNew()) );
    pMenu->addAction( tr("Collapse All"), this, SLOT(slotCollapseAll()) );
    pMenu->addAction( tr("Expand All"), this, SLOT(slotExpandAll()) );
    pMenu->exec( treeWidget()->mapToGlobal( point ) );

    delete pMenu;
}

void AWTreeWidgetFolder::slotNew()
{
    // get object class from first child
    AWTreeWidgetObject *pItemChild = (AWTreeWidgetObject*)child( 0 );
    Q_ASSERT( pItemChild ); // we only exist if there are children
    // our parent must contain the object factory for the class
    AWTreeWidgetObject *pItemParent = (AWTreeWidgetObject*)QTreeWidgetItem::parent();
    AWObject *pObject = (AWObject*)pItemParent->getObject()->getObject( pItemChild->getObject()->metaObject()->className() );
    pObject->slotObjectDialog( treeWidget() );
}

