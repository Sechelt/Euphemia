#include "LibInfo.h"
#include "FRDateTimeEdit.h"

#include "FRForm.h"
#include "FRFormEditorWidget.h"

FRDateTimeEdit::FRDateTimeEdit( FRForm *pForm, const QString &stringName )
    : FRWidget( pForm, stringName )
{
}

FRDateTimeEdit::~FRDateTimeEdit()
{
}

QPixmap FRDateTimeEdit::getIcon()
{
    return QPixmap( ":FR/DateTimeEdit" );
}

void FRDateTimeEdit::doCreateObject( FRFormEditorCanvas *pParent )
{
    Q_ASSERT( !pObject );
    QWidget *pWidget = new QDateTimeEdit( pParent );
    pObject = pWidget;
    pWidget->setGeometry( getGeometry() );
    pWidget->setVisible( true );
    pParent->getOverlay()->raise();
}

