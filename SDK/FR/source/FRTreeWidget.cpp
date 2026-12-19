#include "LibInfo.h"
#include "FRTreeWidget.h"

#include "FRForm.h"
#include "FRFormEditorWidget.h"

FRTreeWidget::FRTreeWidget( FRForm *pForm, const QString &stringName )
    : FRWidget( pForm, stringName )
{
}

FRTreeWidget::~FRTreeWidget()
{
}

QPixmap FRTreeWidget::getIcon()
{
    return QPixmap( ":FR/TreeWidget" );
}

void FRTreeWidget::doCreateObject( FRFormEditorCanvas *pParent )
{
    Q_ASSERT( !pObject );
    QWidget *pWidget = new QTreeWidget( pParent );
    pObject = pWidget;
    doPostCreateObject( pParent );
}

