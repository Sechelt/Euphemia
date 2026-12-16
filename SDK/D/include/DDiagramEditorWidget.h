#ifndef H_DDiagramEditorWidget
#define H_DDiagramEditorWidget

#include <WZoomWidget.h>
#include <WPen.h>
#include <WBrush.h>
#include <WText.h>
#include <WObjectHAlignComboBox.h>
#include <WObjectVAlignComboBox.h>
#include <WShapeSizeComboBox.h>
#include <WCoordWidget.h>
#include <WRulerWidget.h>

#include <ADObjectSelectionManager.h>

#include <AWEditorWidget.h>

class DGraphicsSceneProxy;
class DGraphicsView;
class DDiagram;
class DObject;

/*!
 * \brief An editor for a diagram or diagram based object.
 * 
 * This editor has its own; graphics view, tool bar (cut,copy,paste etc), status bar (zoom, etc).
 * The diagram provides the scene.
 * File open/close, any panner, property editors, object browser etc is outside of this editor. So it does not contain all UI.
 * 
 * This prevents clutter in the main app UI as different classes of editors come-and-go.
 * It also makes changing focus from one editor class to another more simplistic within the main app code.
 * 
 * \author pharvey (2026-12-15)
 */
class DDiagramEditorWidget : public AWEditorWidget
{
    Q_OBJECT
public:
    DDiagramEditorWidget( DDiagram *pDiagram, QWidget *pParent = nullptr );
    virtual ~DDiagramEditorWidget();

    // SETTERS
    virtual void setRuler( bool b = true );

    // GETTERS
    virtual DDiagram *              getDiagram();
    virtual AWPalWidget *           getPalWidget() override;
    virtual AWPanWidget *           getPanWidget() override;

    virtual DGraphicsSceneProxy *   getScene();
    virtual DGraphicsView *         getView() { return pView; }
    virtual WRulerWidget *          getRuler( Qt::Orientation n );
    virtual bool                    isRuler() { return pRulerCorner; };

    virtual void doGoTo( DObject *p );

protected:
    DDiagram *                  pDiagram;
    
    // selection
    // ADObjectSelectionManager *  pSelectionManager;
    // QList<ADObject *>           listSelected;

    DGraphicsView * pView;
    QVBoxLayout *   pLayoutCentral;

    // menu
    QMenu *pMenuEdit;
    QAction *pActionCut; 
    QAction *pActionCopy; 
    QAction *pActionPaste; 
    QAction *pActionUndo;
    QAction *pActionRedo;
    QAction *pActionSelectAll;
    QAction *pActionSelectNone;
    QAction *pActionGroup;
    QAction *pActionUngroup;
    QAction *pActionToFront;
    QAction *pActionToBack;
    QAction *pActionOptimizeSize;
    QAction *pActionSize16;
    QAction *pActionSize32;
    QAction *pActionSize48;
    QAction *pActionSize64;
    QAction *pActionSize96;
    QAction *pActionSize128;
    QAction *pActionResetTransformation;
    QAction *pActionSnapGrid; 
    QAction *pActionDelete; 

    QMenu *pMenuView;
    QAction *pActionPageBreaks; 
    QAction *pActionGrid; 
    QAction *pActionRuler; 
    QAction *pActionCrossHairs; 

    QMenu *pMenuSettings;
    QAction *pActionSettingsGrid; 
    QAction *pActionSettingsRuler; 

    // toolbar controls
    WPenButton *            pPenButton;
    WBrushButton *          pBrushButton;
    WTextButton *           pTextButton;
    WObjectHAlignComboBox * pAlignHObjectWidget;
    WObjectVAlignComboBox * pAlignVObjectWidget;
    WShapeSizeComboBox *    pShapeSize;
    QComboBox *             pClassesWidget;

    // statusbar controls
    WCoordWidget *  plabelCell;
    WCoordWidget *  plabelPixel;
    WZoomWidget *   pZoom;

    // ruler
    QHBoxLayout *       pLayoutHTop;
    QVBoxLayout *       pLayoutRulerLeft;
    QVBoxLayout *       pLayoutVTop;
    WRulerCornerWidget *pRulerCorner;
    WRulerWidget *      pRulerH;
    WRulerWidget *      pRulerV;
 
    virtual void doInitCentralArea();
    virtual void doInitActions();
    virtual void doInitMenus();
    virtual void doInitToolbar();
    virtual void doInitStatusBar();

protected slots:
    virtual void slotSelectionChanged( bool );
    virtual void slotSettingRulerChanged();
    virtual void slotClipboardChanged( QClipboard::Mode );
};

#endif


