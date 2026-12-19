#include "LibInfo.h"
#include "FRTextEdit.h"

#include "FRForm.h"
#include "FRFormEditorWidget.h"

FRTextEdit::FRTextEdit( FRForm *pForm, const QString &stringName )
    : FRWidget( pForm, stringName )
{
}

FRTextEdit::~FRTextEdit()
{
}

QPixmap FRTextEdit::getIcon()
{
    return QPixmap( ":FR/TextEdit" );
}

void FRTextEdit::doCreateObject( FRFormEditorCanvas *pParent )
{
    Q_ASSERT( !pObject );
    QWidget *pWidget = new QTextEdit( pParent );
    pObject = pWidget;
    pWidget->setGeometry( getGeometry() );
    pWidget->setVisible( true );
    pParent->getOverlay()->raise();
}

