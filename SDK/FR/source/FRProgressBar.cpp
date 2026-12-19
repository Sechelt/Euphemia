#include "LibInfo.h"
#include "FRProgressBar.h"

#include "FRForm.h"
#include "FRFormEditorWidget.h"

FRProgressBar::FRProgressBar( FRForm *pForm, const QString &stringName )
    : FRWidget( pForm, stringName )
{
}

FRProgressBar::~FRProgressBar()
{
}

QPixmap FRProgressBar::getIcon()
{
    return QPixmap( ":FR/ProgressBar" );
}

void FRProgressBar::doCreateObject( FRFormEditorCanvas *pParent )
{
    Q_ASSERT( !pObject );
    QWidget *pWidget = new QProgressBar( pParent );
    pObject = pWidget;
    pWidget->setGeometry( getGeometry() );
    pWidget->setVisible( true );
    pParent->getOverlay()->raise();
}

