#include "LibInfo.h"
#include "FRPlainTextEdit.h"

#include "FRForm.h"
#include "FRFormEditorWidget.h"

FRPlainTextEdit::FRPlainTextEdit( FRForm *pForm, const QString &stringName )
    : FRWidget( pForm, stringName )
{
}

FRPlainTextEdit::~FRPlainTextEdit()
{
}

QPixmap FRPlainTextEdit::getIcon()
{
    return QPixmap( ":FR/PlainTextEdit" );
}

void FRPlainTextEdit::doCreateObject( FRFormEditorCanvas *pParent )
{
    Q_ASSERT( !pObject );
    QWidget *pWidget = new QPlainTextEdit( pParent );
    pObject = pWidget;
    pWidget->setGeometry( getGeometry() );
    pWidget->setVisible( true );
    pParent->getOverlay()->raise();
}

