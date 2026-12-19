#include "LibInfo.h"
#include "FROpenGLWidget.h"

#include "FRForm.h"
#include "FRFormEditorWidget.h"

FROpenGLWidget::FROpenGLWidget( FRForm *pForm, const QString &stringName )
    : FRWidget( pForm, stringName )
{
}

FROpenGLWidget::~FROpenGLWidget()
{
}

QPixmap FROpenGLWidget::getIcon()
{
    return QPixmap( ":FR/OpenGLWidget" );
}

void FROpenGLWidget::doCreateObject( FRFormEditorCanvas *pParent )
{
    Q_ASSERT( !pObject );
    QWidget *pWidget = new QOpenGLWidget( pParent );
    pObject = pWidget;
    pWidget->setGeometry( getGeometry() );
    pWidget->setVisible( true );
    pParent->getOverlay()->raise();
}

