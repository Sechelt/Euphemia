#ifndef H_AWTreeWidget
#define H_AWTreeWidget

#include "AWObject.h"

class AWTreeWidgetFolder;
class AWTreeWidgetItem;

/*!
 * \class AWTreeWidget 
 * \brief A tree widget with context menu & double-click handling. 
 * 
 * This extends QTreeWidget so that we can handle; 
 * - context menu requests 
 * - double click on an item 
 * - expand/collapse requests 
 *  
 * \sa AWObject 
 *  
 * \author pharvey (10/24/18)
 */
class AWTreeWidget : public QTreeWidget
{
    Q_OBJECT
public:
    AWTreeWidget( QWidget *pParent );
    ~AWTreeWidget();

    virtual void setRoot( AWObject *pObject );

    AWObject *getRoot() { return pRoot; }

protected:
    AWObject *pRoot;

    virtual void doSaveState();
    virtual void doLoadState();

    virtual QStringList mimeTypes() const override;
    virtual void startDrag( Qt::DropActions n ) override;
    virtual void dragMoveEvent( QDragMoveEvent *pEvent ) override;
    virtual void dropEvent( QDropEvent *pEvent ) override;

    virtual bool canDrop( const QPoint &point, const QMimeData *pMimeData, Qt::DropAction nProposedAction );

protected slots:
    virtual void slotContextMenu( const QPoint &point );
    virtual void slotItemClicked( QTreeWidgetItem *pItem, int nColumn );
    virtual void slotItemDoubleClicked( QTreeWidgetItem *pItem, int nColumn );
};

/*!
 * \brief Base class for tree widget items.
 *
 * This provides an interface used by AWTreeWidget.
 * 
 *  \sa AWTreeWidget
 */
class AWTreeWidgetItem : public QObject, public QTreeWidgetItem
{
    Q_OBJECT
public:
    AWTreeWidgetItem( AWTreeWidget * pParent );
    AWTreeWidgetItem( AWTreeWidgetItem * pParent );

    // SETTERS

    // GETTERS
    virtual AWObject *getObject() = 0;

    // DO'rs
    virtual void doMenu( const QPoint & ) {}
    virtual void doClicked() {}
    virtual void doDoubleClicked() {}
    virtual void doConnect() {}
    virtual void doDisconnect() {}

protected slots:
    virtual void slotCollapseAll();
    virtual void slotExpandAll();
};

/*!
 * \brief A tree item to represent an AWObject. 
 *  
 * Events, such as a request for a context menu, are mostly handled by calling 
 * into the AWObject. 
 *  
 * Connects to some AWObject signals. For example; to handle the creation or deletion 
 * of a child AWObject. 
 *  
 * Will indicate selected and/or modified status of AWObject. 
 *  
 * \author pharvey (4/24/20)
 */
class AWTreeWidgetObject : public AWTreeWidgetItem
{
    Q_OBJECT
public:
    AWTreeWidgetObject( AWObject *pObject, AWTreeWidget * pParent );
    AWTreeWidgetObject( AWObject *pObject, AWTreeWidgetItem * pParent );
    virtual ~AWTreeWidgetObject();

    // SETTERS

    // GETTERS
    virtual AWObject *getObject() { return pObject; }

    // DO'rs
    virtual void doMenu( const QPoint &point ) override;
    virtual void doClicked() override;
    virtual void doDoubleClicked() override;
    virtual void doConnect() override;
    virtual void doDisconnect() override;

public slots:
    virtual void slotChildCreated( ADObject *p );
    virtual void slotChildDeleted( ADObject *p );
    virtual void slotSelected( bool );
    virtual void slotModified();
    virtual void slotState();

protected:
    AWObject *pObject;

    QString             getNamePrefix();
    AWTreeWidgetObject *getNewChild( AWObject *pObject );
    AWTreeWidgetFolder *getFolder( AWObject *pObject );

    void doInit( AWObject *pObject ); // do not make virtual - why?   

};

/*!
 * \brief A tree item which exists to group AWObjects into a 'folder' under their parent . 
 *  
 * This is usefull to declutter the object browser. 
 *  
 * The parent tree item will control this - so its pretty dumb. 
 *  
 * The parent (AWTreeWidgetObject) will create one of these when 
 * AWObject::getFolder() is not empty. 
 *  
 * This can *not* be a root item. 
 * The parent tree item for this *must* be a AWTreeWidgetObject. 
 * All of the child tree items *must* be AWTreeWidgetObject. 
 *  
 * \author pharvey (4/24/20)
 */
class AWTreeWidgetFolder : public AWTreeWidgetItem
{
    Q_OBJECT
public:
    AWTreeWidgetFolder( AWTreeWidgetObject *pParent, const QIcon &icon, const QString &s );

    // SETTERS

    // GETTERS
    virtual QString     getText() { return text( 0 ); }
    virtual AWObject *  getObject() { return nullptr; }

    // DO'rs
    virtual void doMenu( const QPoint & ) override;

protected slots:
    void slotNew();
};

#endif

