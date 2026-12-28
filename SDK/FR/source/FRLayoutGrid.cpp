#include "LibInfo.h"
#include "FRLayoutGrid.h"

#include "FRFormEditorWidget.h"
#include "FRForm.h"

FRLayoutGrid::FRLayoutGrid( FRForm *pForm, const QString &stringName )
    : FRLayout( pForm, stringName )
{
}

FRLayoutGrid::~FRLayoutGrid()
{
}

QPixmap FRLayoutGrid::getIcon()
{
    return QPixmap( ":D/LayoutGrid" );
}

QPoint FRLayoutGrid::getDropPoint( const QPoint &pointPos )
{
    return QPoint();
}

QPoint FRLayoutGrid::getDropIndex( const QPoint &pointDropPoint )
{
    return QPoint();
}

bool FRLayoutGrid::doDrop( FRCanvasObject *p, const QPoint &pointDropPoint )
{
    return false;
}

bool FRLayoutGrid::doTake( FRCanvasObject *p )
{
    return false;
}

void FRLayoutGrid::doCreateObject( FRFormEditorCanvas *pParent )
{
    Q_ASSERT( !pObject );
    QLayout *pLayout = new QGridLayout();
    pObject = pLayout;
    doPostCreateObject( pParent );
}

