#include "LibInfo.h"
#include "FRTabWidget.h"

#include "FRForm.h"
#include "FRFormEditorWidget.h"

FRTabWidget::FRTabWidget( FRForm *pForm, const QString &stringName )
    : FRWidget( pForm, stringName )
{
}

FRTabWidget::~FRTabWidget()
{
}

QPixmap FRTabWidget::getIcon()
{
    return QPixmap( ":FR/TabWidget" );
}

void FRTabWidget::doCreateObject( FRFormEditorCanvas *pParent )
{
    Q_ASSERT( !pObject );
    QWidget *pWidget = new QTabWidget( pParent );
    pObject = pWidget;
    pWidget->setGeometry( getGeometry() );
    pWidget->setVisible( true );
    pParent->getOverlay()->raise();
}

