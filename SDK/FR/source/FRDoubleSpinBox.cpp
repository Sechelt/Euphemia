#include "LibInfo.h"
#include "FRDoubleSpinBox.h"

#include "FRForm.h"
#include "FRFormEditorWidget.h"

FRDoubleSpinBox::FRDoubleSpinBox( FRForm *pForm, const QString &stringName )
    : FRWidget( pForm, stringName )
{
}

FRDoubleSpinBox::~FRDoubleSpinBox()
{
}

QPixmap FRDoubleSpinBox::getIcon()
{
    return QPixmap( ":FR/DoubleSpinBox" );
}

void FRDoubleSpinBox::doCreateObject( FRFormEditorCanvas *pParent )
{
    Q_ASSERT( !pObject );
    QWidget *pWidget = new QDoubleSpinBox( pParent );
    pObject = pWidget;
    pWidget->setGeometry( getGeometry() );
    pWidget->setVisible( true );
    pParent->getOverlay()->raise();
}

