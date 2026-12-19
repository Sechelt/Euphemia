#include "LibInfo.h"
#include "FRDialogButtonBox.h"

#include "FRForm.h"
#include "FRFormEditorWidget.h"

FRDialogButtonBox::FRDialogButtonBox( FRForm *pForm, const QString &stringName )
    : FRWidget( pForm, stringName )
{
}

FRDialogButtonBox::~FRDialogButtonBox()
{
}

QPixmap FRDialogButtonBox::getIcon()
{
    return QPixmap( ":FR/DialogButtonBox" );
}

void FRDialogButtonBox::doCreateObject( FRFormEditorCanvas *pParent )
{
    Q_ASSERT( !pObject );
    QWidget *pWidget = new QDialogButtonBox( pParent );
    pObject = pWidget;
    pWidget->setGeometry( getGeometry() );
    pWidget->setVisible( true );
    pParent->getOverlay()->raise();
}

