#ifndef H_DStencilsWidget
#define H_DStencilsWidget

#include <WStackedWidget.h>
#include <WIconLayout.h>
#include <WIconWidget.h>

#include <ADObject.h>

class DFile;
class DStencils;
class DStencil;
class DStencilItem;

/*!
 * \brief A DStencilItem widget.
 *  
 * We extend \sa WIconWidget to include a pointer to the \sa DStencilItem. In this way we can 
 * package for a drag. 
 * 
 * \author pharvey (5/7/20)
 */
class DStencilItemWidget : public WIconWidget
{
    Q_OBJECT
public:
    explicit DStencilItemWidget( QWidget *pWidget, DStencilItem *pStencilItem );
    virtual ~DStencilItemWidget();

    virtual DStencilItem *getStencilItem() { return pStencilItem; }

public slots:
    virtual void slotModified();

protected:
    DStencilItem *pStencilItem;

    void mousePressEvent( QMouseEvent *pMouseEvent ) override;
};

/*!
 * \brief A DStencil widget. 
 *  
 * This contains 0-n DStencilItemWidget's in a WIconLayout.
 *  
 * This populates itself in the constructor and is kept up-to-date via; 
 * \sa slotChildCreated 
 * \sa slotChildDeleted 
 *  
 * \author pharvey (5/7/20)
 */
class DStencilWidget : public QWidget
{
    Q_OBJECT
public:
    explicit DStencilWidget( QWidget *pWidget, DStencil *pStencil );

    virtual DStencil *getStencil() { return pStencil; }

public slots:
    virtual void slotChildCreated( ADObject *p );   // DStencil created
    virtual void slotChildDeleted( ADObject *p );   // DStencil deleted

protected:
    QList<DStencilItemWidget*>  listStencilItemWidgets;
    DStencil *                  pStencil;
    WIconLayout *               pLayout;

    virtual void doConnect( DStencil * );       
    virtual void doDisconnect( DStencil * );

    virtual void doLoad( DStencil *pStencil );
    virtual void doClear();
};

/*!
 * \brief A DStencils widget. 
 *  
 * This is a stack of DStencilWidget's. 
 *  
 * The underlying WStackedWidget provides a combobox for choosing which DStencilWidget to show. 
 *  
 * A workspace (ie DFile) can have 0-1 DStencils.
 * 
 * \author pharvey (5/7/20)
 */
class DStencilsWidget : public WStackedWidget 
{
    Q_OBJECT
public:
    explicit DStencilsWidget( QWidget *pParent );

    // set root right after a DFile is loaded
    // set root to null when clearing DFile or before deleting DFile 
    virtual void setRoot( DFile *p );

protected slots:
    virtual void slotCreatedStencils( ADObject *p );
    virtual void slotDeletedStencils( ADObject *p );

    virtual void slotCreatedStencil( ADObject *p );
    virtual void slotDeletedStencil( ADObject *p );

    virtual void slotModifiedStencil( ADObject *p );

protected:
    // we filter at DFile looking for the create/delete of a DStencils (there can be 0-1)
    DFile *     pRoot       = nullptr;
    // when we have a DStencils we can filter at DStencils - for create/delete of any DStencil (there can be 0-n)
    DStencils * pStencils   = nullptr;

    virtual void doConnectRoot( DFile * );       
    virtual void doDisconnectRoot();

    virtual void doConnectStencils( DStencils * );       
    virtual void doDisconnectStencils();

    virtual void doLoad( DFile *p );
    virtual void doClear();

    // called by doLoad and by slots
    virtual void doCreatedStencils( ADObject *p );
    virtual void doCreatedStencil( ADObject *p );
    virtual void doDeletedStencils( ADObject *p );
    virtual void doDeletedStencil( ADObject *p );

    int indexOf( ADObject * );
};

#endif

