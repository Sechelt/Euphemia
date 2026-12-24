#include "LibInfo.h"
#include "FRFormEditorWidget.h"

#include <AWPanWidget.h>

#include "FRForm.h"
#include "FRFormPalWidget.h"
#include "FREditorLayoutsWidget.h"

//
FRFormEditorWidget::FRFormEditorWidget( FRForm *pForm, QWidget *pParent )
: AWEditorWidget( pForm, pParent )
{
    Q_ASSERT( pForm );
    setObjectName( metaObject()->className() );

    this->pForm = pForm;

    pMdiArea = new QMdiArea( this );
    pMdiArea->setHorizontalScrollBarPolicy( Qt::ScrollBarAsNeeded );
    pMdiArea->setVerticalScrollBarPolicy( Qt::ScrollBarAsNeeded );
    setCentralWidget( pMdiArea );

    // canvas subwindow
    pCanvas = new FRFormEditorCanvas( pForm, this );
    pCanvasWindow = pMdiArea->addSubWindow( pCanvas, Qt::SubWindow | Qt::CustomizeWindowHint | Qt::WindowTitleHint );
    pCanvasWindow->setGeometry( pForm->getGeometry() );
    pCanvasWindow->setWindowTitle( tr("Widget") ); // name is in the tab so no need for it here - just use Widget, Dialog, MainWindow or nothing
    pCanvasWindow->show();
    pCanvasWindow->installEventFilter( this ); // to catch geometry change of window and apply it to canvas - better ways to do this

    // layouts subwindow
    FREditorLayoutsWidget *pLayouts = new FREditorLayoutsWidget( pForm, this );
    pLayoutsWindow = pMdiArea->addSubWindow( pLayouts, Qt::SubWindow | Qt::CustomizeWindowHint | Qt::WindowTitleHint );
    pLayoutsWindow->setWindowTitle( tr("Layouts") );

    doLoadState();
}

FRFormEditorWidget::~FRFormEditorWidget()
{
    doSaveState();
}

QRect FRFormEditorWidget::getGeometryWin()
{
    return pCanvasWindow->geometry();
}

FRFormEditorCanvas *FRFormEditorWidget::getCanvas()     
{ 
    return pCanvas;    
}

FRFormEditorOverlay *FRFormEditorWidget::getOverlay()     
{ 
    return pCanvas->getOverlay();    
}

AWPalWidget *FRFormEditorWidget::getPalWidget()
{
    if ( pPalWidget ) return pPalWidget;
    pPalWidget = new FRForm2PalWidget( this, nullptr );
    return pPalWidget;
}

AWPanWidget *FRFormEditorWidget::getPanWidget()
{
    if ( pPanWidget ) return pPanWidget;
    pPanWidget = new AWPanWidget( this, nullptr );
    return pPanWidget;
}

void FRFormEditorWidget::setGeometryWin( const QRect &r )
{
    pCanvasWindow->setGeometry( r );
}

void FRFormEditorWidget::doSaveState()
{
    QSettings settings;
    QString stringClass = metaObject()->className();
}

void FRFormEditorWidget::doLoadState()
{
    QSettings settings;
    QString stringClass = metaObject()->className();
}

bool FRFormEditorWidget::eventFilter( QObject *pObject, QEvent *pEvent )
{
    bool bReturn = false;

    if ( QMdiSubWindow *pSubWindow = qobject_cast<QMdiSubWindow *>( pObject ) )
    {
        if ( pEvent->type() == QEvent::Move ) 
        {
            bReturn = AWEditorWidget::eventFilter( pObject, pEvent );
            pForm->slotGeometry( pSubWindow->geometry() );
        } 
        else if ( pEvent->type() == QEvent::Resize ) 
        {
            bReturn = AWEditorWidget::eventFilter( pObject, pEvent );
            pForm->slotGeometry( pSubWindow->geometry() );
        }
        else
            bReturn = AWEditorWidget::eventFilter( pObject, pEvent );
    }

    return bReturn;
}

//
FRFormEditorCanvas::FRFormEditorCanvas( FRForm *pForm, QWidget *pParent )
    : QWidget( pParent )
{
    Q_ASSERT( pForm );

    this->pForm = pForm;

    setAcceptDrops( true );
    pOverlay = new FRFormEditorOverlay( pForm, this );
}

FRFormEditorCanvas::~FRFormEditorCanvas()
{
}

FRFormEditorOverlay *FRFormEditorCanvas::getOverlay()
{
    return pOverlay;
}

void FRFormEditorCanvas::mousePressEvent( QMouseEvent *pEvent )
{
    if ( pForm->doMousePress( pEvent ) ) return;
    QWidget::mousePressEvent( pEvent );
}

void FRFormEditorCanvas::mouseMoveEvent( QMouseEvent *pEvent )
{
    if ( pForm->doMouseMove( pEvent ) ) return;
    QWidget::mouseMoveEvent( pEvent );
}

void FRFormEditorCanvas::mouseReleaseEvent( QMouseEvent *pEvent )
{
    if ( pForm->doMouseRelease( pEvent ) ) return;
    QWidget::mouseReleaseEvent( pEvent );
}

void FRFormEditorCanvas::resizeEvent( QResizeEvent *pEvent )
{
    QWidget::resizeEvent( pEvent );
    pOverlay->resize( pEvent->size() );

}

void FRFormEditorCanvas::dragEnterEvent( QDragEnterEvent *pEvent )
{
    if ( pForm->doDragEnter( pEvent ) )
        pEvent->acceptProposedAction();
    else
        pEvent->ignore();
}

void FRFormEditorCanvas::dragMoveEvent( QDragMoveEvent *pEvent )
{
    if ( pForm->doDragMove( pEvent ) )
        pEvent->acceptProposedAction();
    else
        pEvent->ignore();
}

void FRFormEditorCanvas::dropEvent( QDropEvent *pEvent )
{
    if ( pForm->doDrop( pEvent ) )
        pEvent->acceptProposedAction();
    else
        pEvent->ignore();
}

void FRFormEditorCanvas::dragLeaveEvent( QDragLeaveEvent *pEvent )
{
    if ( !pForm->doDragLeave( pEvent ) )
        // pEvent->acceptProposedAction();
    // else
        pEvent->ignore();
}

//
FRFormEditorOverlay::FRFormEditorOverlay( FRForm *pForm, QWidget *pParent )
    : QWidget( pParent )
{
    Q_ASSERT( pForm );

    this->pForm = pForm;
     
    setAttribute( Qt::WA_TransparentForMouseEvents );
    setAttribute( Qt::WA_NoSystemBackground );
    resize( pParent->size() );
    raise();
}

FRFormEditorOverlay::~FRFormEditorOverlay()
{
}

QRect FRFormEditorOverlay::getRect( const QPoint &point, FRFormEditorOverlay::HandleTypes nType )
{
    Q_UNUSED( nType );
    QRect rect = QRect( 0, 0, 8, 8 );
    rect.moveCenter( point );
    return rect;
}

void FRFormEditorOverlay::doPaintHandle( QPainter *pPainter, const QPoint &point, HandleTypes nType )
{
    pPainter->save();

    switch ( nType )
    {
        case HandleTypeTopLeft:
        case HandleTypeBottomRight:
            {
                pPainter->setPen( QPen( Qt::black ) );
                pPainter->setBrush( QBrush( Qt::green ) );
                pPainter->drawRect( getRect( point, nType ) );
            }
            break;
        case HandleTypeMove:
            {
                pPainter->setPen( QPen( Qt::magenta ) );
                pPainter->setBrush( QBrush( Qt::black ) );
                pPainter->drawRect( getRect( point, nType ) );
            }
            break;
        case HandleTypeNone:
            break;
    }

    pPainter->restore();
}

void FRFormEditorOverlay::doPaintIndicator( QPainter *pPainter, const QRect &rect, IndicatorTypes nType )
{
    pPainter->save();

    switch ( nType )
    {
        case IndicatorTypeLayoutTargetPos:
            {
                QRect r = QRect( 0, 0, 10, 10 );
                r.moveCenter( rect.center() );
                QBrush brush( Qt::magenta );
                brush.setStyle( Qt::SolidPattern );
                pPainter->setBrush( brush );
                pPainter->drawEllipse( r ); 
                pPainter->drawText( r.center(), "+" );
            }
            break;
        case IndicatorTypeLayoutTarget:
            {
                QPen pen( Qt::magenta );
                pen.setStyle( Qt::SolidLine );
                pPainter->setPen( pen );
                pPainter->drawRect( rect ); 
            }
            break;
        case IndicatorTypeRect:
            {
                QPen pen( Qt::magenta );
                pen.setStyle( Qt::DashLine );
                pPainter->setPen( pen );
                pPainter->drawRect( rect ); 
            }
            break;
    }

    pPainter->restore();
}

void FRFormEditorOverlay::paintEvent( QPaintEvent *pEvent )
{
    Q_UNUSED( pEvent );

    QPainter painter( this );
    painter.setRenderHint(QPainter::Antialiasing);
    // the form is all-knowing so...
    pForm->doPaintOverlay( this, &painter );
}


