#ifndef H_FRForm
#define H_FRForm

#include <AWObject.h>

class FRCanvas;
class FRFormEditorOverlay;

class FRForm : public AWObject
{
    Q_OBJECT
public:
    enum States
    {
        StateWaiting,
        StatePressObject,
        StatePressHandleTopLeft,
        StatePressHandleBottomRight,
        StatePressHandleMove,
        StateMoveHandleTopLeft,
        StateMoveHandleBottomRight,
        StateMoveHandleMove
    };

    explicit FRForm( ADObject *pParent, const QString &stringName = QString() );
    virtual ~FRForm();

    virtual void setGeometry( const QRect &r );

    virtual QPixmap                     getIcon() override;
    virtual QString                     getFriendlyClassName() override { return tr( "Form" ); }
    virtual ADObjectSelectionManager *  getSelectionManager() { return pSelectionManager; }
    virtual ADObject *                  getObject( const QString &s, ADObject *pObjectParent = nullptr ) override;
    virtual QMenu *                     getContextMenu( QWidget * ) override;
    virtual QRect                       getGeometry() { return rectEditor; }

    virtual QDomElement doSave( QDomDocument *pdomDoc, QDomElement *pdomElemParent ) override;
    virtual bool doLoad( QDomElement *pdomElem ) override;

    virtual bool doMousePress( QMouseEvent *pEvent );
    virtual bool doMouseMove( QMouseEvent *pEvent );
    virtual bool doMouseRelease( QMouseEvent *pEvent );

    virtual bool doDragEnter( QDragEnterEvent *pEvent );
    virtual bool doDragMove( QDragMoveEvent *pEvent );
    virtual bool doDrop( QDropEvent *pEvent );
    virtual void doPaintOverlay( FRFormEditorOverlay *pOverlay, QPainter *pPainter );

public slots:
    virtual bool slotOpenEditor() override;
    virtual bool slotCloseEditor() override;
    virtual void slotSelectAll();
    virtual void slotSelectNone();
    virtual void slotGeometry( const QRect &r );

protected:
    States                      nState  = StateWaiting;
    Qt::MouseButton             nButton = Qt::NoButton;
    QPoint                      pointPress;
    FRCanvas *                  pObject = nullptr;                              // object clicked
    ADObjectSelectionManager *  pSelectionManager;
    QRect                       rectEditor = QRect( 10, 10, 100, 100 );

    virtual bool canDrop( const QMimeData *, const QPoint & );

protected slots:
    virtual void slotChangedSelection();
};

#endif


