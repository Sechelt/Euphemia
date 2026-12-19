#include "LibInfo.h"
#include "FRStackedWidget.h"

#include "FRForm.h"
#include "FRFormEditorWidget.h"

FRStackedWidget::FRStackedWidget( FRForm *pForm, const QString &stringName )
    : FRWidget( pForm, stringName )
{
}

FRStackedWidget::~FRStackedWidget()
{
}

QPixmap FRStackedWidget::getIcon()
{
    return QPixmap( ":FR/StackedWidget" );
}

void FRStackedWidget::doCreateObject( FRFormEditorCanvas *pParent )
{
    Q_ASSERT( !pObject );
    QWidget *pWidget = new QStackedWidget( pParent );
    pObject = pWidget;
    pWidget->setGeometry( getGeometry() );
    pWidget->setVisible( true );
    pParent->getOverlay()->raise();
}

