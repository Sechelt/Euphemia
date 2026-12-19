#include "LibInfo.h"
#include "FRTableWidget.h"

#include "FRForm.h"
#include "FRFormEditorWidget.h"

FRTableWidget::FRTableWidget( FRForm *pForm, const QString &stringName )
    : FRWidget( pForm, stringName )
{
}

FRTableWidget::~FRTableWidget()
{
}

QPixmap FRTableWidget::getIcon()
{
    return QPixmap( ":FR/TableWidget" );
}

void FRTableWidget::doCreateObject( FRFormEditorCanvas *pParent )
{
    Q_ASSERT( !pObject );
    QWidget *pWidget = new QTableWidget( pParent );
    pObject = pWidget;
    pWidget->setGeometry( getGeometry() );
    pWidget->setVisible( true );
    pParent->getOverlay()->raise();
}

