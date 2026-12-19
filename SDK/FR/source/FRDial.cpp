#include "LibInfo.h"
#include "FRDial.h"

#include "FRForm.h"
#include "FRFormEditorWidget.h"

FRDial::FRDial( FRForm *pForm, const QString &stringName )
    : FRWidget( pForm, stringName )
{
}

FRDial::~FRDial()
{
}

QPixmap FRDial::getIcon()
{
    return QPixmap( ":FR/Dial" );
}

void FRDial::doCreateObject( FRFormEditorCanvas *pParent )
{
    Q_ASSERT( !pObject );
    QWidget *pWidget = new QDial( pParent );
    pObject = pWidget;
    pWidget->setGeometry( getGeometry() );
    pWidget->setVisible( true );
    pParent->getOverlay()->raise();
}

