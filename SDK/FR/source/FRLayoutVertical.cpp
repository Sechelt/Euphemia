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

bool FRLayoutVertical::doDrop( FRCanvas *pCanvas, const QPoint &pointDropPoint )
{
    QHBoxLayout *pLayout = (QHBoxLayout*)pObject;
    QRect r;
    int nIndexInsert = -1;

    for ( int i = 0; i < pLayout->count(); ++i )
    {
        QLayoutItem *pItem = pLayout->itemAt( i );
        if ( !pItem ) continue;

        r = pItem->geometry();

        if ( pointDropPoint.y() == r.top() )
            nIndexInsert = i;
        else if ( pointDropPoint.y() == r.bottom() )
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
    r = pLayout->geometry();
    if ( r.contains( pointDropPoint ) )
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

void FRLayoutVertical::doCreateObject( FRFormEditorCanvas *pParent )
{
    Q_UNUSED( pParent );
    Q_ASSERT( !pObject );
    
    pObject = new QVBoxLayout();
    doPostCreateObject();
}


