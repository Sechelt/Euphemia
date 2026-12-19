#include "LibInfo.h"
#include "FRCheckBox.h"

#include "FRForm.h"
#include "FRFormEditorWidget.h"

FRCheckBox::FRCheckBox( FRForm *pForm, const QString &stringName )
    : FRWidget( pForm, stringName )
{
}

FRCheckBox::~FRCheckBox()
{
}

QPixmap FRCheckBox::getIcon()
{
    return QPixmap( ":FR/CheckBox" );
}

void FRCheckBox::doCreateObject( FRFormEditorCanvas *pParent )
{
    Q_ASSERT( !pObject );
    QWidget *pWidget = new QCheckBox( pParent );
    pObject = pWidget;
    pWidget->setGeometry( getGeometry() );
    pWidget->setVisible( true );
    pParent->getOverlay()->raise();
}


