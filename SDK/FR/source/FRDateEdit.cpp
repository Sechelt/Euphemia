#include "LibInfo.h"
#include "FRDateEdit.h"

#include "FRForm.h"
#include "FRFormEditorWidget.h"

FRDateEdit::FRDateEdit( FRForm *pForm, const QString &stringName )
    : FRWidget( pForm, stringName )
{
}

FRDateEdit::~FRDateEdit()
{
}

QPixmap FRDateEdit::getIcon()
{
    return QPixmap( ":FR/DateEdit" );
}

void FRDateEdit::doCreateObject( FRFormEditorCanvas *pParent )
{
    Q_ASSERT( !pObject );
    QWidget *pWidget = new QDateEdit( pParent );
    pObject = pWidget;
    pWidget->setGeometry( getGeometry() );
    pWidget->setVisible( true );
    pParent->getOverlay()->raise();
}

