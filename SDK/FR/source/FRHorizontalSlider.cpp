#include "LibInfo.h"
#include "FRHorizontalSlider.h"

#include "FRForm.h"
#include "FRFormEditorWidget.h"

FRHorizontalSlider::FRHorizontalSlider( FRForm *pForm, const QString &stringName )
    : FRWidget( pForm, stringName )
{
}

FRHorizontalSlider::~FRHorizontalSlider()
{
}

QPixmap FRHorizontalSlider::getIcon()
{
    return QPixmap( ":FR/HorizontalSlider" );
}

void FRHorizontalSlider::doCreateObject( FRFormEditorCanvas *pParent )
{
    Q_ASSERT( !pObject );
    QWidget *pWidget = new QSlider( Qt::Horizontal, pParent );
    pObject = pWidget;
    pWidget->setGeometry( getGeometry() );
    pWidget->setVisible( true );
    pParent->getOverlay()->raise();
}

