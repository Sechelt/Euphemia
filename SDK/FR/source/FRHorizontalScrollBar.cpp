#include "LibInfo.h"
#include "FRHorizontalScrollBar.h"

#include "FRForm.h"
#include "FRFormEditorWidget.h"

FRHorizontalScrollBar::FRHorizontalScrollBar( FRForm *pForm, const QString &stringName )
    : FRWidget( pForm, stringName )
{
}

FRHorizontalScrollBar::~FRHorizontalScrollBar()
{
}

QPixmap FRHorizontalScrollBar::getIcon()
{
    return QPixmap( ":FR/HorizontalScrollBar" );
}

void FRHorizontalScrollBar::doCreateObject( FRFormEditorCanvas *pParent )
{
    Q_ASSERT( !pObject );
    QWidget *pWidget = new QScrollBar( Qt::Horizontal, pParent );
    pObject = pWidget;
    pWidget->setGeometry( getGeometry() );
    pWidget->setVisible( true );
    pParent->getOverlay()->raise();
}

