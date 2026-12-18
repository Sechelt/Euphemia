#ifndef H_FRForm
#define H_FRForm

#include <DDiagram.h>

class FRForm : public DDiagram
{
    Q_OBJECT
public:
    explicit FRForm( ADObject *pParent, const QString &stringName = QString() );
    virtual ~FRForm();

    virtual QPixmap         getIcon();
    virtual QString         getFriendlyClassName() { return tr( "Form" ); }
    virtual ADObject *      getObject( const QString &stringClass, ADObject *pObjectParent = nullptr );

public slots:
    virtual bool slotOpenEditor();

protected:
    virtual DGraphicsProxyItem *getProxy( QGraphicsObject *p );
};

/*************************************************************************************************
 *
 *************************************************************************************************/
class FRForm2 : public AWObject
{
    Q_OBJECT
public:
    explicit FRForm2( ADObject *pParent, const QString &stringName = QString() );
    virtual ~FRForm2();

    virtual QPixmap         getIcon() override;
    virtual QString         getFriendlyClassName() override { return tr( "Form2" ); }
    virtual ADObjectSelectionManager *getSelectionManager() { return pSelectionManager; }
    virtual ADObject *      getObject( const QString &s, ADObject *pObjectParent = nullptr ) override;
    virtual QMenu *         getContextMenu( QWidget * ) override;

    virtual bool doDragEnter( QDragEnterEvent *pEvent );
    virtual bool doDragMove( QDragMoveEvent *pEvent );
    virtual bool doDrop( QDropEvent *pEvent );
    virtual void doPaintOverlay( QPainter *pPainter );

public slots:
    virtual bool slotOpenEditor() override;
    virtual bool slotCloseEditor() override;
    virtual void slotSelectAll();
    virtual void slotSelectNone();

protected:
    ADObjectSelectionManager *  pSelectionManager;

    virtual bool canDrop( const QMimeData *, const QPoint & );

protected slots:
    virtual void slotChangedSelection();
};

#endif


