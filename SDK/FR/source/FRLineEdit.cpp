#include "LibInfo.h"
#include "FRLineEdit.h"

#include "FRForm.h"
#include "FRFormEditorWidget.h"

FRLineEdit::FRLineEdit( FRForm *pForm, const QString &stringName )
    : FRWidget( pForm, stringName )
{
}

FRLineEdit::~FRLineEdit()
{
}

QPixmap FRLineEdit::getIcon()
{
    return QPixmap( ":FR/LineEdit" );
}

void FRLineEdit::doCreateObject( FRFormEditorCanvas *pParent )
{
    Q_ASSERT( !pObject );
    QWidget *pWidget = new QLineEdit( pParent );
    pObject = pWidget;
    pWidget->setGeometry( getGeometry() );
    pWidget->setVisible( true );
    pParent->getOverlay()->raise();
}

