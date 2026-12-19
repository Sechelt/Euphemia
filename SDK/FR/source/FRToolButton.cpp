#include "LibInfo.h"
#include "FRToolButton.h"

#include "FRForm.h"
#include "FRFormEditorWidget.h"

FRToolButton::FRToolButton( FRForm *pForm, const QString &stringName )
    : FRWidget( pForm, stringName )
{
}

FRToolButton::~FRToolButton()
{
}

QPixmap FRToolButton::getIcon()
{
    return QPixmap( ":FR/ToolButton" );
}

void FRToolButton::doCreateObject( FRFormEditorCanvas *pParent )
{
    Q_ASSERT( !pObject );
    QWidget *pWidget = new QToolButton( pParent );
    pObject = pWidget;
    pWidget->setGeometry( getGeometry() );
    pWidget->setVisible( true );
    pParent->getOverlay()->raise();
}

