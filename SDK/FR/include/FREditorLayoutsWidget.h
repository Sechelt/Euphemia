#ifndef H_FREditorLayoutsWidget
#define H_FREditorLayoutsWidget

#include "FRForm.h"
#include "FRLayout.h"

class FREditorLayoutsWidgetItem;

/*!
 * \brief A tree widget which only shows any layouts for the \sa FRForm.
 * 
 * There is a checkbox for each item which allows a single layout to
 * be identified as the target for a DragDrop or MoveDrop. 
 * 
 * This is to solve the confusion caused by having many layouts (often nested)
 * on a \sa FRForm.
 * 
 * The root of the tree widget is the form because during design there may be
 * more than one top-level layout (as the User juggles things around).
 * 
 * \author pharvey (2026-12-21)
 */
class FREditorLayoutsWidget : public QTreeWidget
{
    Q_OBJECT
public:
    FREditorLayoutsWidget( FRForm *pForm, QWidget *pParent );
    ~FREditorLayoutsWidget();

    void doStartUncheckOthers( FREditorLayoutsWidgetItem *pItem );
    void doStopUncheckOthers( FREditorLayoutsWidgetItem *pItem );
    FREditorLayoutsWidgetItem *isUncheckingOthers() { return pItem; }

public slots:
    void slotChildCreated( ADObject *p );
    void slotChildDeleted( ADObject *p );

protected:
    FRForm *pForm = nullptr;
    FREditorLayoutsWidgetItem *pItem = nullptr; // item which is unchecking others

    void doSaveState();
    void doLoadState();

protected slots:
    void slotContextMenu( const QPoint &point );
    void slotItemClicked( QTreeWidgetItem *pItem, int nColumn );
    void slotItemDoubleClicked( QTreeWidgetItem *pItem, int nColumn );
};

class FREditorLayoutsWidgetItem : public QObject, public QTreeWidgetItem
{
    Q_OBJECT
public:
    friend class FREditorLayoutsWidget;
    FREditorLayoutsWidgetItem( FRLayout *pLayout, FREditorLayoutsWidget * pParent );
    FREditorLayoutsWidgetItem( FRLayout *pLayout, FREditorLayoutsWidgetItem * pParent );
    ~FREditorLayoutsWidgetItem();

    // SETTERS
    void setData( int nColumn, int nRole, const QVariant &v ) override;

    // GETTERS
    FRLayout *getLayout() { return pLayout; }

    // DO'rs
    void doMenu( const QPoint &point );
    void doClicked();
    void doDoubleClicked();
    void doConnect();
    void doDisconnect();

public slots:
    void slotChildCreated( ADObject *p );
    void slotChildDeleted( ADObject *p );
    void slotSelected( bool );
    void slotModified();

protected:
    FRLayout *pLayout;

    void doLoad( FRLayout *pLayout ); // do not make virtual - why?   
    void doUncheckOthers( FREditorLayoutsWidgetItem *pItem );
};

#endif

