#include "LibInfo.h"
#include "FRCalendarWidget.h"

#include "FRForm.h"
#include "FRFormEditorWidget.h"

FRCalendarWidget::FRCalendarWidget( FRForm *pForm, const QString &stringName )
    : FRWidget( pForm, stringName )
{
}

FRCalendarWidget::~FRCalendarWidget()
{
}

QPixmap FRCalendarWidget::getIcon()
{
    return QPixmap( ":FR/CalendarWidget" );
}

void FRCalendarWidget::doCreateObject( FRFormEditorCanvas *pParent )
{
    Q_ASSERT( !pObject );
    QWidget *pWidget = new QCalendarWidget( pParent );
    pObject = pWidget;
    pWidget->setGeometry( getGeometry() );
    pWidget->setVisible( true );
    pParent->getOverlay()->raise();
}



