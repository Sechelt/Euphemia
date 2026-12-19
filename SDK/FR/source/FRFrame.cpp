#include "LibInfo.h"
#include "FRFrame.h"

#include "FRForm.h"
#include "FRFormEditorWidget.h"

FRFrame::FRFrame( FRForm *pForm, const QString &stringName )
    : FRWidget( pForm, stringName )
{
}

FRFrame::~FRFrame()
{
}

QPixmap FRFrame::getIcon()
{
    return QPixmap( ":FR/Frame" );
}

void FRFrame::doCreateObject( FRFormEditorCanvas *pParent )
{
    Q_ASSERT( !pObject );
    QWidget *pWidget = new QFrame( pParent );
    pObject = pWidget;
    pWidget->setGeometry( getGeometry() );
    pWidget->setVisible( true );
    pParent->getOverlay()->raise();
}

