#include "LibInfo.h"
#include "FRTextBrowser.h"

#include "FRForm.h"
#include "FRFormEditorWidget.h"

FRTextBrowser::FRTextBrowser( FRForm *pForm, const QString &stringName )
    : FRWidget( pForm, stringName )
{
}

FRTextBrowser::~FRTextBrowser()
{
}

QPixmap FRTextBrowser::getIcon()
{
    return QPixmap( ":FR/TextBrowser" );
}

void FRTextBrowser::doCreateObject( FRFormEditorCanvas *pParent )
{
    Q_ASSERT( !pObject );
    QWidget *pWidget = new QTextBrowser( pParent );
    pObject = pWidget;
    pWidget->setGeometry( getGeometry() );
    pWidget->setVisible( true );
    pParent->getOverlay()->raise();
}

