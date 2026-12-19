#include "LibInfo.h"
#include "FRSpinBox.h"

#include "FRForm.h"
#include "FRFormEditorWidget.h"

FRSpinBox::FRSpinBox( FRForm *pForm, const QString &stringName )
    : FRWidget( pForm, stringName )
{
}

FRSpinBox::~FRSpinBox()
{
}

QPixmap FRSpinBox::getIcon()
{
    return QPixmap( ":FR/SpinBox" );
}

void FRSpinBox::doCreateObject( FRFormEditorCanvas *pParent )
{
    Q_ASSERT( !pObject );
    QWidget *pWidget = new QSpinBox( pParent );
    pObject = pWidget;
    pWidget->setGeometry( getGeometry() );
    pWidget->setVisible( true );
    pParent->getOverlay()->raise();
}

