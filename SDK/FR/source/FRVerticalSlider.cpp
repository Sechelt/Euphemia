#include "LibInfo.h"
#include "FRVerticalSlider.h"

#include "FRForm.h"
#include "FRFormEditorWidget.h"

FRVerticalSlider::FRVerticalSlider( FRForm *pForm, const QString &stringName )
    : FRWidget( pForm, stringName )
{
}

FRVerticalSlider::~FRVerticalSlider()
{
}

QPixmap FRVerticalSlider::getIcon()
{
    return QPixmap( ":FR/VerticalSlider" );
}

void FRVerticalSlider::doCreateObject( FRFormEditorCanvas *pParent )
{
    Q_ASSERT( !pObject );
    QWidget *pWidget = new QSlider( Qt::Vertical, pParent );
    pObject = pWidget;
    pWidget->setGeometry( getGeometry() );
    pWidget->setVisible( true );
    pParent->getOverlay()->raise();
}

