#include "LibInfo.h"
#include "FRToolBox.h"

#include "FRForm.h"
#include "FRFormEditorWidget.h"

FRToolBox::FRToolBox( FRForm *pForm, const QString &stringName )
    : FRWidget( pForm, stringName )
{
}

FRToolBox::~FRToolBox()
{
}

QPixmap FRToolBox::getIcon()
{
    return QPixmap( ":FR/ToolBox" );
}

void FRToolBox::doCreateObject( FRFormEditorCanvas *pParent )
{
    Q_ASSERT( !pObject );
    QWidget *pWidget = new QToolBox( pParent );
    pObject = pWidget;
    pWidget->setGeometry( getGeometry() );
    pWidget->setVisible( true );
    pParent->getOverlay()->raise();
}

