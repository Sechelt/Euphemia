#include "LibInfo.h"
#include "FRLCDNumber.h"

#include "FRForm.h"
#include "FRFormEditorWidget.h"

FRLCDNumber::FRLCDNumber( FRForm *pForm, const QString &stringName )
    : FRWidget( pForm, stringName )
{
}

FRLCDNumber::~FRLCDNumber()
{
}

QPixmap FRLCDNumber::getIcon()
{
    return QPixmap( ":FR/LCDNumber" );
}

void FRLCDNumber::doCreateObject( FRFormEditorCanvas *pParent )
{
    Q_ASSERT( !pObject );
    QWidget *pWidget = new QLCDNumber( pParent );
    pObject = pWidget;
    pWidget->setGeometry( getGeometry() );
    pWidget->setVisible( true );
    pParent->getOverlay()->raise();
}

