#ifndef H_FRFormEditorWidget
#define H_FRFormEditorWidget

#include <AWEditorWidget.h>

class FRForm;
class FRFormEditorCanvas;
class FRFormEditorOverlay;

// the main window of the editor - contains toolbar, status bar, etc as needed and is an MDI with a single sub-window
class FRFormEditorWidget : public AWEditorWidget
{
    Q_OBJECT
public:
    FRFormEditorWidget( FRForm *pForm, QWidget *pParent );
    virtual ~FRFormEditorWidget();

    QRect                   getGeometryWin();
    FRFormEditorCanvas *    getCanvas();
    FRFormEditorOverlay *   getOverlay();
    AWPalWidget *           getPalWidget() override;
    AWPanWidget *           getPanWidget() override;

    void setGeometryWin( const QRect &r );

protected:
    FRForm *                pForm;
    QMdiArea *              pMdiArea;
    QMdiSubWindow *         pMdiSubWindow;
    FRFormEditorCanvas *    pCanvas;

    void doSaveState();
    void doLoadState();

    bool eventFilter( QObject *pObject, QEvent *pEvent ) override;
};

//
class FRFormEditorCanvas : public QWidget
{
    Q_OBJECT
public:
    FRFormEditorCanvas( FRForm *pForm, QWidget *pParent );
    virtual ~FRFormEditorCanvas();

    FRFormEditorOverlay *getOverlay();

protected:
    FRForm *pForm;
    FRFormEditorOverlay *pOverlay;

    //
    void mousePressEvent( QMouseEvent *pEvent ) override;
    void mouseMoveEvent( QMouseEvent *pEvent ) override;
    void mouseReleaseEvent( QMouseEvent *pEvent ) override;
    //
    void dragEnterEvent( QDragEnterEvent *pEvent ) override;
    void dragMoveEvent( QDragMoveEvent *pEvent ) override;
    void dropEvent( QDropEvent *pEvent ) override;
    //
    void resizeEvent( QResizeEvent *pEvent ) override;
};

// the foreground - we paint handles, selection indicator(s) and drop target indicator here 
class FRFormEditorOverlay : public QWidget
{
    Q_OBJECT
public:
    enum HandleTypes
    {
        HandleTypeNone,             // used to indicate no handle
        HandleTypeTopLeft,
        HandleTypeBottomRight,
        HandleTypeMove
    };

    enum IndicatorTypes
    {
        IndicatorTypeLayoutTargetPos,
        IndicatorTypeRect
    };

    FRFormEditorOverlay( FRForm *pForm, QWidget *pParent );
    virtual ~FRFormEditorOverlay();

    QRect getRect( const QPoint &point, FRFormEditorOverlay::HandleTypes nType );

    void doPaintHandle( QPainter *pPainter, const QPoint &point, HandleTypes nType );
    void doPaintIndicator( QPainter *pPainter, const QRect &rect, IndicatorTypes nType );

protected:
    FRForm *pForm;

    void paintEvent( QPaintEvent * ) override;
};


#endif


