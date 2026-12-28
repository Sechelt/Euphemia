#include "LibInfo.h"
#include "FRLayoutVertical.h"

#include "FRFormEditorWidget.h"
#include "FRForm.h"

FRLayoutVertical::FRLayoutVertical( FRForm *pForm, const QString &stringName )
    : FRLayoutLinear( pForm, stringName )
{
}

FRLayoutVertical::~FRLayoutVertical()
{
}

QPixmap FRLayoutVertical::getIcon()
{
    return QPixmap( ":D/LayoutVertical" );
}

QPoint FRLayoutVertical::getDropPoint( const QPoint &pointPos )
{
    QVBoxLayout *pLayout = (QVBoxLayout*)pObject;
    QRect r;

    for ( int i = 0; i < pLayout->count(); ++i )
    {
        QLayoutItem *pItem = pLayout->itemAt( i );
        if ( !pItem ) continue;

        r = pItem->geometry();
        if ( r.contains( pointPos ) )
        {
            if ( pointPos.y() - r.top() < r.bottom() - pointPos.y() )
                return QPoint( r.center().x(), r.top() );
            else
                return QPoint( r.center().x(), r.bottom() );
        }
    }

    // no items so use layout rect
    r = pLayout->geometry();
    if ( r.contains( pointPos ) )
    {
        if ( pointPos.y() - r.top() < r.bottom() - pointPos.y() )
            return QPoint( r.center().x(), r.top() );
        else
            return QPoint( r.center().x(), r.bottom() );
    }

    return QPoint();
}

QPoint FRLayoutVertical::getDropIndex( const QPoint &pointDropPoint )
{
    return QPoint();
}

bool FRLayoutVertical::doDrop( FRCanvasObject *pCanvas, const QPoint &pointDropPoint )
{
    QHBoxLayout *pLayout = (QHBoxLayout*)pObject;
    QRect rectItem;
    int nIndexInsert = -1;

    for ( int i = 0; i < pLayout->count(); ++i )
    {
        QLayoutItem *pItem = pLayout->itemAt( i );
        if ( !pItem ) continue;

        rectItem = pItem->geometry();

        if ( pointDropPoint.y() == rectItem.top() )
            nIndexInsert = i;
        else if ( pointDropPoint.y() == rectItem.bottom() )
            nIndexInsert = i + 1;

        if ( nIndexInsert >= 0 )
        {
            if ( pCanvas->inherits( "FRWidget" ) )
            {
                pLayout->insertWidget( nIndexInsert, (QWidget*)pCanvas->getObject() );
                return true;
            }
            if ( pCanvas->inherits( "FRLayout" ) )
            {
                pLayout->insertLayout( nIndexInsert, (QLayout*)pCanvas->getObject() );
                return true;
            }
        }
    }

    // no items so use layout rect
    // contains includes boundry
    rectItem = pLayout->geometry();
    if ( rectItem.contains( pointDropPoint ) )
    {
        if ( pCanvas->inherits( "FRWidget" ) )
        {
            pLayout->addWidget( (QWidget*)pCanvas->getObject() );
            return true;
        }
        if ( pCanvas->inherits( "FRLayout" ) )
        {
            pLayout->addLayout( (QLayout*)pCanvas->getObject() );
            return true;
        }
    }

    return false;
}

bool FRLayoutVertical::doTake( FRCanvasObject *p )
{
    return false;
}

void FRLayoutVertical::doCreateObject( FRFormEditorCanvas *pParent )
{
    Q_ASSERT( !pObject );
    
    pObject = new QVBoxLayout( pParent ); // pParent is nullptr unless we are the root layout
    doPostCreateObject( pParent );
}


