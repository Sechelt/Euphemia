#include "LibInfo.h"
#include "FRScrollArea.h"

#include "FRForm.h"
#include "FRFormEditorWidget.h"

FRScrollArea::FRScrollArea( FRForm *pForm, const QString &stringName )
    : FRWidget( pForm, stringName )
{
}

FRScrollArea::~FRScrollArea()
{
}

QPixmap FRScrollArea::getIcon()
{
    return QPixmap( ":FR/ScrollArea" );
}

void FRScrollArea::doCreateObject( FRFormEditorCanvas *pParent )
{
    Q_ASSERT( !pObject );
    QWidget *pWidget = new QScrollArea( pParent );
    pObject = pWidget;
    pWidget->setGeometry( getGeometry() );
    pWidget->setVisible( true );
    pParent->getOverlay()->raise();
}

