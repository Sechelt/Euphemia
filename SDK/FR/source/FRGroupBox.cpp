#include "LibInfo.h"
#include "FRGroupBox.h"

#include "FRForm.h"
#include "FRFormEditorWidget.h"

FRGroupBox::FRGroupBox( FRForm *pForm, const QString &stringName )
    : FRWidget( pForm, stringName )
{
}

FRGroupBox::~FRGroupBox()
{
}

QPixmap FRGroupBox::getIcon()
{
    return QPixmap( ":FR/GroupBox" );
}

void FRGroupBox::doCreateObject( FRFormEditorCanvas *pParent )
{
    Q_ASSERT( !pObject );
    QWidget *pWidget = new QGroupBox( pParent );
    pObject = pWidget;
    pWidget->setGeometry( getGeometry() );
    pWidget->setVisible( true );
    pParent->getOverlay()->raise();
}

