#include "LibInfo.h"
#include "FRListWidget.h"

#include "FRForm.h"
#include "FRFormEditorWidget.h"

FRListWidget::FRListWidget( FRForm *pForm, const QString &stringName )
    : FRWidget( pForm, stringName )
{
}

FRListWidget::~FRListWidget()
{
}

QPixmap FRListWidget::getIcon()
{
    return QPixmap( ":FR/ListWidget" );
}

void FRListWidget::doCreateObject( FRFormEditorCanvas *pParent )
{
    Q_ASSERT( !pObject );
    QWidget *pWidget = new QListWidget( pParent );
    pObject = pWidget;
    pWidget->setGeometry( getGeometry() );
    pWidget->setVisible( true );
    pParent->getOverlay()->raise();
}

