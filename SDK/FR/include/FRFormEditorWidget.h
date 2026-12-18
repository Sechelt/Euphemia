#ifndef H_FRFormEditorWidget
#define H_FRFormEditorWidget

#include <DDiagramEditorWidget.h>

class FRForm;

class FRFormEditorWidget : public DDiagramEditorWidget
{
    Q_OBJECT
public:
    FRFormEditorWidget( FRForm *pForm, QWidget *pParent = nullptr );
    virtual ~FRFormEditorWidget();

    virtual AWPalWidget *getPalWidget();
};

/*************************************************************************************************
 *
 *************************************************************************************************/
class FRForm2;
class FRForm2EditorScrollArea;
class FRForm2EditorCanvas;
class FRForm2EditorOverlay;

class FRForm2EditorWidget : public AWEditorWidget
{
    Q_OBJECT
public:
    FRForm2EditorWidget( FRForm2 *pForm, QWidget *pParent );
    virtual ~FRForm2EditorWidget();

    FRForm2EditorScrollArea *   getScrollArea();
    FRForm2EditorCanvas *       getCanvas();
    FRForm2EditorOverlay *      getOverlay();
    AWPalWidget *               getPalWidget() override;
    AWPanWidget *               getPanWidget() override;

protected:
    FRForm2EditorScrollArea *pEditorScrollArea = nullptr;

    void doSaveState();
    void doLoadState();
};

class FRForm2EditorScrollArea : public QWidget
{
    Q_OBJECT
public:
    FRForm2EditorScrollArea( FRForm2 *pForm, QWidget *pParent );
    virtual ~FRForm2EditorScrollArea();

    FRForm2EditorCanvas *   getCanvas();
    FRForm2EditorOverlay *  getOverlay();

protected:
    FRForm2EditorCanvas *pCanvas = nullptr;
};

class FRForm2EditorCanvas : public QWidget
{
    Q_OBJECT
public:
    FRForm2EditorCanvas( FRForm2 *pForm, QWidget *pParent );
    virtual ~FRForm2EditorCanvas();

    FRForm2EditorOverlay *getOverlay();

protected:
    FRForm2 *pForm;
    FRForm2EditorOverlay *pOverlay;

    void dragEnterEvent( QDragEnterEvent *pEvent ) override;
    void dragMoveEvent( QDragMoveEvent *pEvent ) override;
    void dropEvent( QDropEvent *pEvent ) override;
    void resizeEvent( QResizeEvent *pEvent ) override;
};

class FRForm2EditorOverlay : public QWidget
{
    Q_OBJECT
public:
    FRForm2EditorOverlay( FRForm2 *pForm, QWidget *pParent );
    virtual ~FRForm2EditorOverlay();

protected:
    FRForm2 *pForm;

    void paintEvent( QPaintEvent * ) override;
};

#endif


