#include "LibInfo.h"
#include "FRVerticalScrollBar.h"

#include "FRForm.h"
#include "FRFormEditorWidget.h"

FRVerticalScrollBar::FRVerticalScrollBar( FRForm *pForm, const QString &stringName )
    : FRWidget( pForm, stringName )
{
}

FRVerticalScrollBar::~FRVerticalScrollBar()
{
}

QPixmap FRVerticalScrollBar::getIcon()
{
    return QPixmap( ":FR/VerticalScrollBar" );
}

void FRVerticalScrollBar::doCreateObject( FRFormEditorCanvas *pParent )
{
    Q_ASSERT( !pObject );
    QWidget *pWidget = new QScrollBar( Qt::Vertical, pParent );
    pObject = pWidget;
    pWidget->setGeometry( getGeometry() );
    pWidget->setVisible( true );
    pParent->getOverlay()->raise();
}

