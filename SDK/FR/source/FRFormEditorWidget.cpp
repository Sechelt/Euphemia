#include "LibInfo.h"
#include "FRFormEditorWidget.h"

#include <AWPanWidget.h>

#include "FRForm.h"
#include "FRFormPalWidget.h"

FRFormEditorWidget::FRFormEditorWidget( FRForm *pForm, QWidget *pParent )
    : DDiagramEditorWidget( pForm, pParent )
{
}

FRFormEditorWidget::~FRFormEditorWidget()
{
}

AWPalWidget *FRFormEditorWidget::getPalWidget()
{
    if ( pPalWidget ) return pPalWidget;
    pPalWidget = new FRFormPalWidget( this );
    return pPalWidget;
}

/*************************************************************************************************
 *
 *************************************************************************************************/

//
FRForm2EditorWidget::FRForm2EditorWidget( FRForm2 *pForm, QWidget *pParent )
: AWEditorWidget( pForm, pParent )
{
    Q_ASSERT( pForm );
    setObjectName( metaObject()->className() );

    pEditorScrollArea = new FRForm2EditorScrollArea( pForm, this );
    setCentralWidget( pEditorScrollArea );

    doLoadState();
}

FRForm2EditorWidget::~FRForm2EditorWidget()
{
    doSaveState();
}

FRForm2EditorScrollArea *FRForm2EditorWidget::getScrollArea() 
{ 
    return pEditorScrollArea;                 
}

FRForm2EditorCanvas *FRForm2EditorWidget::getCanvas()     
{ 
    return pEditorScrollArea->getCanvas();    
}

FRForm2EditorOverlay *FRForm2EditorWidget::getOverlay()     
{ 
    return pEditorScrollArea->getOverlay();    
}

AWPalWidget *FRForm2EditorWidget::getPalWidget()
{
    if ( pPalWidget ) return pPalWidget;
    pPalWidget = new FRForm2PalWidget( this, nullptr );
    return pPalWidget;
}

AWPanWidget *FRForm2EditorWidget::getPanWidget()
{
    if ( pPanWidget ) return pPanWidget;
    pPanWidget = new AWPanWidget( this, nullptr );
    return pPanWidget;
}

void FRForm2EditorWidget::doSaveState()
{
    QSettings settings;
    QString stringClass = metaObject()->className();
//    settings.setValue( stringClass + "/SplitterSizes", pSplitter->saveState() );
}

void FRForm2EditorWidget::doLoadState()
{
    QSettings settings;
    QString stringClass = metaObject()->className();
//    pSplitter->restoreState( settings.value( stringClass + "/SplitterSizes").toByteArray() );
}

//
FRForm2EditorScrollArea::FRForm2EditorScrollArea( FRForm2 *pForm, QWidget *pParent )
    : QWidget( pParent )
{
    QVBoxLayout *pLayoutTop = new QVBoxLayout( this );

    QScrollArea *pScrollArea = new QScrollArea( this );
    pScrollArea->setWidgetResizable(true);

    pCanvas = new FRForm2EditorCanvas( pForm, this );

    pScrollArea->setWidget( pCanvas );
    pLayoutTop->addWidget( pScrollArea );
}

FRForm2EditorScrollArea::~FRForm2EditorScrollArea()
{
}

FRForm2EditorCanvas *FRForm2EditorScrollArea::getCanvas() 
{ 
    return pCanvas; 
}

FRForm2EditorOverlay *FRForm2EditorScrollArea::getOverlay()
{
    return pCanvas->getOverlay();
}

//
FRForm2EditorCanvas::FRForm2EditorCanvas( FRForm2 *pForm, QWidget *pParent )
    : QWidget( pParent )
{
    Q_ASSERT( pForm );

    this->pForm = pForm;

    pOverlay = new FRForm2EditorOverlay( pForm, this );
     
    setAcceptDrops( true );
}

FRForm2EditorCanvas::~FRForm2EditorCanvas()
{
}

FRForm2EditorOverlay *FRForm2EditorCanvas::getOverlay()
{
    return pOverlay;
}

void FRForm2EditorCanvas::dragEnterEvent( QDragEnterEvent *pEvent )
{
    if ( pForm->doDragEnter( pEvent ) )
        pEvent->acceptProposedAction();
    else
        pEvent->ignore();
}

void FRForm2EditorCanvas::dragMoveEvent( QDragMoveEvent *pEvent )
{
    if ( pForm->doDragMove( pEvent ) )
        pEvent->acceptProposedAction();
    else
        pEvent->ignore();
}

void FRForm2EditorCanvas::dropEvent( QDropEvent *pEvent )
{
    if ( pForm->doDrop( pEvent ) )
        pEvent->acceptProposedAction();
    else
        pEvent->ignore();
}

void FRForm2EditorCanvas::resizeEvent( QResizeEvent *pEvent )
{
    QWidget::resizeEvent( pEvent );
    pOverlay->resize( pEvent->size() );

}

//
FRForm2EditorOverlay::FRForm2EditorOverlay( FRForm2 *pForm, QWidget *pParent )
    : QWidget( pParent )
{
    Q_ASSERT( pForm );

    this->pForm = pForm;
     
    setAttribute( Qt::WA_TransparentForMouseEvents );
    setAttribute( Qt::WA_NoSystemBackground );
    resize( pParent->size() );
    raise();
}

FRForm2EditorOverlay::~FRForm2EditorOverlay()
{
}

void FRForm2EditorOverlay::paintEvent( QPaintEvent *pEvent )
{
    Q_UNUSED( pEvent );

    QPainter painter( this );
    painter.setRenderHint(QPainter::Antialiasing);

    pForm->doPaintOverlay( &painter );
}

