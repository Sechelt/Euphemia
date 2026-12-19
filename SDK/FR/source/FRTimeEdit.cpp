#include "LibInfo.h"
#include "FRTimeEdit.h"

#include "FRForm.h"
#include "FRFormEditorWidget.h"

FRTimeEdit::FRTimeEdit( FRForm *pForm, const QString &stringName )
    : FRWidget( pForm, stringName )
{
}

FRTimeEdit::~FRTimeEdit()
{
}

QPixmap FRTimeEdit::getIcon()
{
    return QPixmap( ":FR/TimeEdit" );
}

void FRTimeEdit::doCreateObject( FRFormEditorCanvas *pParent )
{
    Q_ASSERT( !pObject );
    QWidget *pWidget = new QTimeEdit( pParent );
    pObject = pWidget;
    pWidget->setGeometry( getGeometry() );
    pWidget->setVisible( true );
    pParent->getOverlay()->raise();
}

