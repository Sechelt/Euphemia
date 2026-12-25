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

void FRLineEdit::setText( const QString &s )
{
    stringText = s;
    if ( !pObject ) return;

    QLineEdit *pLineEdit = (QLineEdit*)pObject;
    pLineEdit->setText( stringText );
    emit signalChangedText( stringText );
}

void FRLineEdit::setAlignment( Qt::Alignment n )
{
    nAlignment = n;
    if ( !pObject ) return;

    QLineEdit *pLineEdit = (QLineEdit*)pObject;
    pLineEdit->setAlignment( nAlignment );
    emit signalChangedAlignment( nAlignment );
}

void FRLineEdit::setEchoMode( QLineEdit::EchoMode n )
{
    nEchoMode = n;
    if ( !pObject ) return;

    QLineEdit *pLineEdit = (QLineEdit*)pObject;
    pLineEdit->setEchoMode( nEchoMode );
    emit signalChangedEchoMode( nEchoMode );
}

void FRLineEdit::setInputMask( const QString &s )
{
    stringInputMask = s;
    if ( !pObject ) return;

    QLineEdit *pLineEdit = (QLineEdit*)pObject;
    pLineEdit->setInputMask( stringInputMask );
    emit signalChangedInputMask( stringInputMask );
}

void FRLineEdit::setMaxLength( int n )
{
    nMaxLength = n;
    if ( !pObject ) return;

    QLineEdit *pLineEdit = (QLineEdit*)pObject;
    pLineEdit->setMaxLength( nMaxLength );
    emit signalChangedMaxLength( nMaxLength );
}

void FRLineEdit::setReadOnly( bool b ) 
{
    bReadOnly = b;
    if ( !pObject ) return;

    QLineEdit *pLineEdit = (QLineEdit*)pObject;
    pLineEdit->setReadOnly( bReadOnly );
    emit signalChangedReadOnly( bReadOnly );
}

QPixmap FRLineEdit::getIcon()
{
    return QPixmap( ":FR/LineEdit" );
}

AWDataWidget *FRLineEdit::getObjectWidget( QWidget *pWidgetParent )
{
    AWDataWidget *p = FRWidget::getObjectWidget( pWidgetParent );

    p->insertTab( 1, new FRLineEditPropWidget( this, p, Qt::Horizontal ), tr("Line Edit") );

    p->setCurrentIndex( 0 );

    return p;
}

AWPropWidget *FRLineEdit::getPropWidget( QWidget *pWidgetParent )
{
    AWPropWidget *pPropWidget = FRWidget::getPropWidget( pWidgetParent );

    pPropWidget->insertWidget( 1, tr("Line Edit"), new FRLineEditPropWidget( this, pPropWidget, Qt::Vertical ) );

    return pPropWidget;

}

QDomElement FRLineEdit::doSave( QDomDocument *pdomDoc, QDomElement *pdomElemParent )
{
    QDomElement domElemThis = FRWidget::doSave( pdomDoc, pdomElemParent );

    domElemThis.setAttribute( "Text", stringText );
    domElemThis.setAttribute( "Alignment", nAlignment );
    domElemThis.setAttribute( "EchoMode", nEchoMode );
    domElemThis.setAttribute( "InputMask", stringInputMask );
    domElemThis.setAttribute( "MaxLength", nMaxLength );
    domElemThis.setAttribute( "ReadOnly", bReadOnly );

    return domElemThis;
}

bool FRLineEdit::doLoad( QDomElement *pdomElemThis )
{
    FRWidget::doLoad( pdomElemThis );

    QString stringAttribute;

    stringText      = pdomElemThis->attribute( "Text", "" );
    nAlignment      = (Qt::Alignment)(pdomElemThis->attribute( "Alignment", QString::number( Qt::AlignLeft | Qt::AlignVCenter ) ).toInt());
    nEchoMode       = (QLineEdit::EchoMode)pdomElemThis->attribute( "EchoMode", QString::number( QLineEdit::Normal ) ).toInt();
    stringInputMask = pdomElemThis->attribute( "InputMask", "" );
    nMaxLength      = pdomElemThis->attribute( "MaxLength", "0" ).toInt();
    bReadOnly       = pdomElemThis->attribute( "ReadOnly", "0" ).toInt();

    return true;
}

void FRLineEdit::doCreateObject( FRFormEditorCanvas *pParent )
{
    Q_ASSERT( !pObject );
    QWidget *pWidget = new QLineEdit( pParent );
    pObject = pWidget;
    doPostCreateObject( pParent );
}

void FRLineEdit::slotText( const QString &s )
{
    if ( s == getText() ) return;
    setText( s );
    setModified();
}

void FRLineEdit::slotAlignment( Qt::Alignment n )
{
    if ( n == getAlignment() ) return;
    setAlignment( n );
    setModified();
}

void FRLineEdit::slotEchoMode( QLineEdit::EchoMode n )
{
    if ( n == getEchoMode() ) return;
    setEchoMode( n );
    setModified();
}

void FRLineEdit::slotInputMask( const QString &s )
{
    if ( s == getInputMask() ) return;
    setInputMask( s );
    setModified();
}

void FRLineEdit::slotMaxLength( int n )
{
    if ( n == getMaxLength() ) return;
    setMaxLength( n );
    setModified();
}

void FRLineEdit::slotReadOnly( bool b )
{
    if ( b == getReadOnly() ) return;
    setReadOnly( b );
    setModified();
}

/***********************************************************************************************
 *
 ***********************************************************************************************/
FRLineEditPropWidget::FRLineEditPropWidget( FRLineEdit *p, QWidget *pParent, Qt::Orientation n )
    : QWidget( pParent )
{
    pObject = p;

    pLineEditText = new QLineEdit( pObject->getText(), this );
    connect( pLineEditText, SIGNAL(textEdited(const QString &)), pObject, SLOT(slotText(const QString &)) );
    connect( pObject, SIGNAL(signalChangedText(const QString &)), SLOT(slotText(const QString &)) );

    pAlignment = new WTextAlignWidget( pObject->getAlignment(), this, n );
    connect( pAlignment, SIGNAL(signalChanged(Qt::Alignment)), pObject, SLOT(slotAlignment(Qt::Alignment)) );
    connect( pObject, SIGNAL(signalChangedAlignment(Qt::Alignment)), SLOT(slotAlignment(Qt::Alignment)) );

    pEchoMode = new QComboBox( this );
    pEchoMode->addItem( tr("Normal"), (int)QLineEdit::Normal );
    pEchoMode->addItem( tr("NoEcho"), (int)QLineEdit::NoEcho );
    pEchoMode->addItem( tr("Password"), (int)QLineEdit::Password );
    pEchoMode->addItem( tr("PasswordEchoOnEdit"), (int)QLineEdit::PasswordEchoOnEdit );
    pEchoMode->setCurrentIndex( pEchoMode->findData( int(pObject->getEchoMode()), int(Qt::UserRole) ) );
    connect( pEchoMode, SIGNAL(currentIndexChanged(int)), SLOT(slotEchoModeSelected(int)) );

    pInputMask = new QLineEdit( pObject->getText(), this );
    connect( pInputMask, SIGNAL(textEdited(const QString &)), pObject, SLOT(slotInputMask(const QString &)) );
    connect( pObject, SIGNAL(signalChangedText(const QString &)), SLOT(slotInputMask(const QString &)) );

    pMaxLength = new QSpinBox( this );
    pMaxLength->setMinimum( 0 );
    pMaxLength->setMaximum( 32767 );
    pMaxLength->setValue( pObject->getMaxLength() );
    connect( pMaxLength, SIGNAL(valueChanged(int)), pObject, SLOT(slotMaxLength(int)) );
    connect( pObject, SIGNAL(signalChangedMaxLength(int)), this, SLOT(slotMaxLength(int)) );

    pReadOnly = new QCheckBox( this );
    pReadOnly->setChecked( pObject->getReadOnly() );
    connect( pReadOnly, SIGNAL(clicked(bool)), pObject, SLOT(slotReadOnly(bool)) );
    connect( pObject, SIGNAL(signalChangedReadOnly(bool)), this, SLOT(slotReadOnly(bool)) );

    QLayout *pLayout;
    if ( n == Qt::Vertical )
        pLayout = new QVBoxLayout( this );
    else
        pLayout = new QHBoxLayout( this );

    pLayout->addWidget( new QLabel( tr( "Text:" ), this ) );
    pLayout->addWidget( pLineEditText );
    pLayout->addWidget( new QLabel( tr( "Alignment:" ), this ) );
    pLayout->addWidget( pAlignment );
    pLayout->addWidget( new QLabel( tr( "Echo Mode:" ), this ) );
    pLayout->addWidget( pEchoMode );
    pLayout->addWidget( new QLabel( tr( "Input Mask:" ), this ) );
    pLayout->addWidget( pInputMask );
    pLayout->addWidget( new QLabel( tr( "Max Length:" ), this ) );
    pLayout->addWidget( pMaxLength );
    pLayout->addWidget( new QLabel( tr( "Read Only:" ), this ) );
    pLayout->addWidget( pReadOnly );
//    pLayout->addStretch( 10 );

}

void FRLineEditPropWidget::slotText( const QString &s )
{
    if ( s == pLineEditText->text() ) return; // avoid glitching the text editing
    pLineEditText->setText( s );
}

void FRLineEditPropWidget::slotAlignment( Qt::Alignment n )
{
    if ( n == pAlignment->getAlignment() ) return;
    pAlignment->setAlignment( n );
}

void FRLineEditPropWidget::slotEchoMode( QLineEdit::EchoMode n )
{
    QLineEdit::EchoMode nEchoMode = QLineEdit::EchoMode(pEchoMode->currentData( Qt::UserRole ).toInt());
    if ( n == nEchoMode ) return;
    pEchoMode->setCurrentIndex( pEchoMode->findData( int(n), int(Qt::UserRole) ) );
}

void FRLineEditPropWidget::slotInputMask( const QString &s )
{
    if ( s == pInputMask->text() ) return;
    pInputMask->setText( s );
}

void FRLineEditPropWidget::slotMaxLength( int n )
{
    if ( n == pMaxLength->value() ) return;
    pMaxLength->setValue( n );
}

void FRLineEditPropWidget::slotReadOnly( bool b )
{
    if ( b == pReadOnly->isChecked() ) return;
    pReadOnly->setChecked( b );
}

void FRLineEditPropWidget::slotEchoModeSelected( int nIndex )
{
    if ( pEchoMode->itemData( nIndex ).isNull() ) return;
    QLineEdit::EchoMode n = QLineEdit::EchoMode(pEchoMode->itemData( nIndex ).toInt());
    pObject->setEchoMode( n );
}


