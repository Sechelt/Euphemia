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

// accepts and returns point in editor coords
QPoint FRLayoutHorizontal::getDropPoint( const QPoint &point )
{
    QHBoxLayout *pLayout = (QHBoxLayout*)pObject;

    // use parentWidget as it works for nested layouts
    QWidget *pWidget = pLayout->parentWidget();
    if ( !pWidget ) return QPoint();

    QPoint pointPos = point - pWidget->geometry().topLeft();
    QRect r;

    for ( int i = 0; i < pLayout->count(); ++i )
    {
        QLayoutItem *pItem = pLayout->itemAt( i );
        if ( !pItem ) continue;

        r = pItem->geometry();
        if ( r.contains( pointPos ) )
        {
            if ( pointPos.x() - r.left() < r.right() - pointPos.x() )
                return QPoint( r.left(), r.center().y() ) + pWidget->geometry().topLeft();
            else
                return QPoint( r.right(), r.center().y() ) + pWidget->geometry().topLeft();
        }
    }

    // no items so use layout rect
    r = pLayout->geometry();
    if ( r.contains( pointPos ) )
    {
        if ( pointPos.x() - r.left() < r.right() - pointPos.x() )
            return QPoint( r.left(), r.center().y() ) + pWidget->geometry().topLeft();
        else
            return QPoint( r.right(), r.center().y() ) + pWidget->geometry().topLeft();
    }

    return QPoint();
}

// accepts point in editor coords
bool FRLayoutHorizontal::doDrop( FRCanvas *pCanvas, const QPoint &point )
{
    QHBoxLayout *pLayout = (QHBoxLayout*)pObject;

    if ( !pLayout->parentWidget() ) return false;

    QPoint pointDropPoint = point - pLayout->parentWidget()->geometry().topLeft();
    QRect rectItem;
    int nIndex = -1;

    for ( int i = 0; i < pLayout->count(); ++i )
    {
        QLayoutItem *pItem = pLayout->itemAt( i );
        if ( !pItem ) continue;

        rectItem = pItem->geometry();
        if ( pointDropPoint.x() == rectItem.left() )
            nIndex = i;
        else if ( pointDropPoint.x() == rectItem.right() )
            nIndex = i + 1;
        if ( nIndex >= 0 )
        {
            if ( pCanvas->inherits( "FRWidget" ) )
            {
                pLayout->insertWidget( nIndex, (QWidget*)pCanvas->getObject() );
                return true;
            }
            if ( pCanvas->inherits( "FRLayout" ) )
            {
                pLayout->insertLayout( nIndex, (QLayout*)pCanvas->getObject() );
                return true;
            }
        }
    }

    // no items so use layout rect
    // contains includes boundry
    if ( pLayout->geometry().contains( pointDropPoint ) )
    {
        if ( pCanvas->inherits( "FRWidget" ) )
        {
            QWidget *pWidget = (QWidget*)pCanvas->getObject();
            pLayout->addWidget( pWidget );
        }
        else if ( pCanvas->inherits( "FRLayout" ) )
            pLayout->addLayout( (QLayout*)pCanvas->getObject() );
        else
            return false;

        return true;
    }

    return false;
}

void FRLayoutHorizontal::doCreateObject( FRFormEditorCanvas *pParent )
{
    Q_UNUSED( pParent );
    Q_ASSERT( !pObject );

    pWidget = new QWidget( pParent );
    pWidget->setAttribute( Qt::WA_TransparentForMouseEvents );
    pWidget->setAttribute( Qt::WA_NoSystemBackground );

    pObject = new QHBoxLayout( pWidget );

    doPostCreateObject();
}


