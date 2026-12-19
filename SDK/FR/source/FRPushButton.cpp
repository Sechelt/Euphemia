#include "LibInfo.h"
#include "FRPushButton.h"

#include "FRForm.h"
#include "FRFormEditorWidget.h"

FRPushButton::FRPushButton( FRForm *pForm, const QString &stringName )
    : FRWidget( pForm, stringName )
{
}

FRPushButton::~FRPushButton()
{
}

QPixmap FRPushButton::getIcon()
{
    return QPixmap( ":FR/PushButton" );
}

void FRPushButton::doCreateObject( FRFormEditorCanvas *pParent )
{
    Q_ASSERT( !pObject );
    QWidget *pWidget = new QPushButton( pParent );
    pObject = pWidget;
    pWidget->setGeometry( getGeometry() );
    pWidget->setVisible( true );
    pParent->getOverlay()->raise();
}

