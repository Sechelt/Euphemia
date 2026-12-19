#include "LibInfo.h"
#include "FRRadioButton.h"

#include "FRForm.h"
#include "FRFormEditorWidget.h"

FRRadioButton::FRRadioButton( FRForm *pForm, const QString &stringName )
    : FRWidget( pForm, stringName )
{
}

FRRadioButton::~FRRadioButton()
{
}

QPixmap FRRadioButton::getIcon()
{
    return QPixmap( ":FR/RadioButton" );
}

void FRRadioButton::doCreateObject( FRFormEditorCanvas *pParent )
{
    Q_ASSERT( !pObject );
    QWidget *pWidget = new QRadioButton( pParent );
    pObject = pWidget;
    pWidget->setGeometry( getGeometry() );
    pWidget->setVisible( true );
    pParent->getOverlay()->raise();
}

