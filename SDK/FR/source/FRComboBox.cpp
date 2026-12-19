#include "LibInfo.h"
#include "FRComboBox.h"

#include "FRForm.h"
#include "FRFormEditorWidget.h"

FRComboBox::FRComboBox( FRForm *pForm, const QString &stringName )
    : FRWidget( pForm, stringName )
{
}

FRComboBox::~FRComboBox()
{
}

QPixmap FRComboBox::getIcon()
{
    return QPixmap( ":FR/ComboBox" );
}

void FRComboBox::doCreateObject( FRFormEditorCanvas *pParent )
{
    Q_ASSERT( !pObject );
    QWidget *pWidget = new QComboBox( pParent );
    pObject = pWidget;
    pWidget->setGeometry( getGeometry() );
    pWidget->setVisible( true );
    pParent->getOverlay()->raise();
}


