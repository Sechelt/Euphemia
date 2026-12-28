#ifndef H_FRForm
#define H_FRForm

#include <AWObject.h>

class FRCanvasObject;
class FRLayout;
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
    virtual bool doDragLeave( QDragLeaveEvent *pEvent );
    virtual void doPaintOverlay( FRFormEditorOverlay *pOverlay, QPainter *pPainter );
    virtual void doPaintOverlayTarget( FRFormEditorOverlay *pOverlay, QPainter *pPainter, FRLayout *pLayout );

public slots:
    virtual bool slotOpenEditor() override;
    virtual bool slotCloseEditor() override;
    virtual void slotSelectAll();
    virtual void slotSelectNone();
    virtual void slotGeometry( const QRect &r );

protected:
    States                      nState  = StateWaiting;
    Qt::MouseButton             nButton = Qt::NoButton;
    QPoint                      pointPress;                                     /*!< where mouse pressed    */
    QPoint                      pointMouse;                                     /*!< where mouse is         */
    QPoint                      pointIndicator;                                 /*!< layout drop indicator  */
    FRCanvasObject *                  pObject = nullptr;                              /*!< object mouse pressed   */
    ADObjectSelectionManager *  pSelectionManager;
    QRect                       rectEditor = QRect( 10, 10, 100, 100 );
    FRLayout *                  pLayoutRoot = nullptr;                          /*!< top-level layout 1-1   */
    FRLayout *                  pTarget = nullptr;                              /*!< drop target (if any)   */

    virtual FRLayout *getTarget( ADObject * );

    void doCycleSelection();

    virtual bool canDrop( const QMimeData *, const QPoint & );
    virtual bool isLayout( const QString &stringClass );

protected slots:
    virtual void slotChangedSelection();
};

#endif


