#include "LibInfo.h"
#include "FRLayoutHorizontal.h"

#include "FRFormEditorWidget.h"
#include "FRForm.h"

FRLayoutHorizontal::FRLayoutHorizontal( FRForm *pForm, const QString &stringName )
    : FRLayoutLinear( pForm, stringName )
{
}

FRLayoutHorizontal::~FRLayoutHorizontal()
{
}

QPixmap FRLayoutHorizontal::getIcon()
{
    return QPixmap( ":D/LayoutHorizontal" );
}

QPoint FRLayoutHorizontal::getDropPoint( const QPoint &point )
{
    FRHBoxLayout *pLayout = (FRHBoxLayout*)pObject;
    QRect r;

    QPoint pointPos     = point;
    QPoint pointOffset  = QPoint( 0, 0 );
    if ( pWidget )
    {
        pointOffset = pWidget->geometry().topLeft();
        pointPos = point - pointOffset;
    }

    // no items so use layout rect
    if ( pLayout->count() < 1 )
    {
        r = pLayout->geometry();
        if ( r.contains( pointPos ) )
        {
            if ( pointPos.x() - r.left() < r.right() - pointPos.x() )
                return QPoint( r.left(), r.center().y() ) + pointOffset;
            else
                return QPoint( r.right(), r.center().y() ) + pointOffset;
        }
    }

    // use layout items
    for ( int i = 0; i < pLayout->count(); ++i )
    {
        QLayoutItem *pItem = pLayout->itemAt( i );
        if ( !pItem ) continue;

        r = pItem->geometry();
        if ( r.contains( pointPos ) )
        {
            if ( pointPos.x() - r.left() < r.right() - pointPos.x() )
                return QPoint( r.left(), r.center().y() ) + pointOffset;
            else
                return QPoint( r.right(), r.center().y() ) + pointOffset;
        }
    }

    return QPoint();
}

QPoint FRLayoutHorizontal::getDropIndex( const QPoint &pointDropPoint )
{
    // pointDropPoint needs to be on a boundry to work - so as returned by getDropPoint

    if ( pointDropPoint.isNull() ) return QPoint();
    if ( pointDropPoint.x() < 0 ) return QPoint();

    FRHBoxLayout *pLayout = (FRHBoxLayout*)pObject;
    QRect rectItem;
    int nIndexInsert = -1;

    QPoint pointPos     = pointDropPoint;
    QPoint pointOffset  = QPoint( 0, 0 );
    if ( pWidget )
    {
        pointOffset = pWidget->geometry().topLeft();
        pointPos = pointDropPoint - pointOffset;
    }

    // left or right boundary of a layout item (cell)
    for ( int i = 0; i < pLayout->count(); ++i )
    {
        QLayoutItem *pItem = pLayout->itemAt( i );
        if ( !pItem ) continue;

        rectItem = pItem->geometry();
        if ( pointPos.x() == rectItem.left() )
            nIndexInsert = i;
        else if ( pointPos.x() == rectItem.right() )
            nIndexInsert = i + 1;

        if ( nIndexInsert >= 0 )
            return QPoint( nIndexInsert, -1 );
    }

    // no items but on left or right boundary of entire layout
    // - contains() includes boundry
    if ( pLayout->geometry().contains( pointPos ) )
        return QPoint( 0, -1 );

    // pointDropPoint not from getDropPoint?
    return QPoint();
}

bool FRLayoutHorizontal::doDrop( FRCanvasObject *pCanvas, const QPoint &pointDropPoint )
{
    QPoint pointIndex = getDropIndex( pointDropPoint );
    if ( pointIndex.isNull() ) return false;
    if ( pointIndex.x() < 0 ) return false;

    FRHBoxLayout *pLayout = (FRHBoxLayout*)pObject;

    //  \todo   Catch when a FRCanvasObject is deleted (ie in the object browser)
    //          so we can update vectorItems.

    if ( pCanvas->inherits( "FRWidget" ) )
    {
        pLayout->insertWidget( pointIndex.x(), (QWidget*)pCanvas->getObject() );
        vectorItems.insert( pointIndex.x(), pCanvas );
        pCanvas->setLayout( this );
        doConnect( pCanvas ); // we use vectorItems so this may not be needed but does not hurt
    }
    else if ( pCanvas->inherits( "FRLayout" ) )
    {
        //  \todo   delete temp background widget
        //          - reparent layout and all widgets in it to the canvas
        //          - any sub layouts will follow their parent layout
        //          - delete background
        pLayout->insertLayout( pointIndex.x(), (QLayout*)pCanvas->getObject() );
        vectorItems.insert( pointIndex.x(), pCanvas );
        pCanvas->setLayout( this );
        doConnect( pCanvas ); // we use vectorItems so this may not be needed but does not hurt
    }
    else
        return false;

    return true;
}

bool FRLayoutHorizontal::doTake( FRCanvasObject *pCanvasObject )
{
    int nIndex = vectorItems.indexOf( pCanvasObject );
    Q_ASSERT( nIndex >= 0 );

    FRHBoxLayout *      pLayout = (FRHBoxLayout*)pObject;
    FRFormEditorWidget *pEditor = (FRFormEditorWidget*)pForm->getEditorWidget();
    FRFormEditorCanvas *pCanvas = pEditor->getCanvas();

    if ( pCanvasObject->inherits( "FRWidget" ) )
    {
        QWidget *pWidgetObject = (QWidget*)pCanvasObject->getObject();
        pLayout->removeWidget( pWidgetObject );
        pCanvasObject->setLayout( nullptr );
        doDisconnect( pCanvasObject );
        vectorItems.removeOne( pCanvasObject );

        pWidgetObject->setParent( pCanvas );

        // was it on a temp background widget?
        if ( pWidget )
        {
            // adjust coords so suitable for pCanvas
            QRect rect = r;
            rect.setTopLeft( rect.topLeft() + pWidget->geometry().topLeft() );
            pCanvasObject->setGeometry( rect );
        }

        pCanvasObject->setVisible( true );
    }
    else if ( pCanvasObject->inherits( "FRLayout" ) )
    {
        // \todo    create temp background widget
        //          - create background
        //          - reparent layout (incl any qwidgets in it) to the temp widget background
        //          - any sub layouts will follow their parent layout
        QLayout *pLayout2 = (QLayout*)pCanvasObject->getObject();
        pLayout->removeItem( pLayout2 );
        pCanvasObject->setLayout( nullptr );
        doDisconnect( pCanvasObject );
        vectorItems.removeOne( pCanvasObject );
    }
    else
        return false;

    return true;
}

void FRLayoutHorizontal::doCreateObject( FRFormEditorCanvas *pParentWidget )
{
    Q_ASSERT( !pObject );

    FRHBoxLayout *pHBoxLayout = nullptr;

    // are we nested?
    if ( parent()->inherits( "FRForm" ) )
    {
        // not nested...
        // create a temp background widget so we can have 'floating' layouts 
        pWidget = new QWidget( pParentWidget );
#ifdef Q_OS_WIN
        pWidget->setAttribute( Qt::FramelessWindowHints );          // needed on win to make WA_TranslucentBackground work
#endif
//        pWidget->setAttribute( Qt::WA_TranslucentBackground );      // transparent
        pWidget->setAttribute( Qt::WA_TransparentForMouseEvents );  // no mouse events - we rely on the canvas widget

pWidget->setAttribute( Qt::WA_StyledBackground, true );
pWidget->setStyleSheet( "background-color: #2b2b2b;" );

        pObject = pHBoxLayout = new FRHBoxLayout( pWidget, this );
        doPostCreateObject( pParentWidget );
        pWidget->setVisible( true );
    }
    else
    {
        // nested...
printf( "[PAH][%s][%s][%d] TODO\n", __FILE__, __FUNCTION__, __LINE__ );
    }

    Q_ASSERT( pHBoxLayout );

    // add items to layout
    //  - assumes all of our widgets have been created
    //  - we will create any nested layouts
    for ( int n = 0; n < vectorItems.count(); n++ )
    {
        FRCanvasObject *pCanvasObject = vectorItems.at( n );
        if ( pCanvasObject->inherits( "FRWidget" ) )
        {
            Q_ASSERT( pCanvasObject->getObject() );
            pHBoxLayout->addWidget( (QWidget*)pCanvasObject->getObject() );   // widget reparented
            pCanvasObject->setLayout( this );
        }
        else if ( pCanvasObject->inherits( "FRLayout" ) )
        {
printf( "[PAH][%s][%s][%d] TODO\n", __FILE__, __FUNCTION__, __LINE__ );
        }
    }
}

/****************************************************************************
 *
 ****************************************************************************/

FRHBoxLayout::FRHBoxLayout( QWidget *pParent, FRLayoutHorizontal *p )
    : QHBoxLayout( pParent )
{
    pLayoutData = p;
}

FRHBoxLayout::FRHBoxLayout( FRLayoutHorizontal *p )
    : QHBoxLayout()
{
    pLayoutData = p;
}

void FRHBoxLayout::setGeometry( const QRect &rect )
{
    // are we managed?
    if ( parent()->inherits( "QLayout" ) )
    {
        QRect r = geometry();
        QHBoxLayout::setGeometry( rect );
        // short circuit or?
        if ( r != geometry() ) pLayoutData->setGeometryByLayout( geometry() );
        return;
    }
    QHBoxLayout::setGeometry( rect );
}


