#include "LibInfo.h"
#include "FRLabel.h"

#include "FRForm.h"
#include "FRFormEditorWidget.h"

FRLabel::FRLabel( FRForm *pForm, const QString &stringName )
    : FRWidget( pForm, stringName )
{
}

FRLabel::~FRLabel()
{
}

void FRLabel::setName( const QString &s )                   
{
    FRWidget::setName( s );  
    if ( !pObject ) return;

    QLabel *pLabel = (QLabel*)pObject;
    pLabel->setText( s );
}                                                              

QPixmap FRLabel::getIcon()
{
    return QPixmap( ":FR/Label" );
}

AWPropWidget *FRLabel::getPropWidget( QWidget *pWidgetParent )
{
    AWPropWidget *pPropWidget = FRObject::getPropWidget( pWidgetParent );

    pPropWidget->addWidget( tr("Text"), new FRLabelPropWidget( this, pPropWidget ) );

    return pPropWidget;

}

void FRLabel::doCreateObject( FRFormEditorCanvas *pParent )
{
    Q_ASSERT( !pObject );
    QLabel *pLabel = new QLabel( pParent );
    pObject = pLabel;
    pLabel->setText( getName() );
//    pLabel->setPixmap( getIcon() );
    pLabel->setGeometry( getGeometry() );
    pLabel->setVisible( true );
    // overlay needs to be on top
    pParent->getOverlay()->raise();
}

//
FRLabelPropWidget::FRLabelPropWidget( FRLabel *p, QWidget *pParent )
    : QWidget( pParent )
{
    pLabel = p;
/*
    FRGraphicsProxyObject *pProxy = (FRGraphicsProxyObject*)pLabel->getProxy();  
    Q_ASSERT( pProxy );

    pWidget = (QLabel*)pProxy->widget();
    Q_ASSERT( pLabel );

    QVBoxLayout *pLayoutTop = new QVBoxLayout( this );
    QFormLayout *pLayout = new QFormLayout();

    pLineEditText = new QLineEdit( pWidget->text(), this );
    pLayout->addRow( tr( "Text:" ), pLineEditText );
    connect( pLineEditText, SIGNAL(editingFinished()), SLOT(slotText()) );

    pJustify = new WTextHAlignComboBox( pLabel->getTextHAlign(), this );
    pLayout->addRow( tr( "Justify:" ), pJustify );
    connect( pJustify, SIGNAL(signalChanged(Qt::AlignmentFlag)), pLabel, SLOT(slotTextHAlign(Qt::AlignmentFlag)) );

    pAlign = new WTextVAlignComboBox( pLabel->getTextVAlign(), this );
    pLayout->addRow( tr( "Align:" ), pAlign );
    connect( pAlign, SIGNAL(signalChanged(Qt::AlignmentFlag)), pLabel, SLOT(slotTextVAlign(Qt::AlignmentFlag)) );

    pLayoutTop->addLayout( pLayout );
    pLayoutTop->addStretch( 10 );

    connect( pLabel, SIGNAL(signalModified()), SLOT(slotModified()) );
*/
}

void FRLabelPropWidget::slotText()     
{
//    pWidget->setText( pLineEditText->text() );
}

void FRLabelPropWidget::slotModified()
{
/*
    pLineEditText->setText( pWidget->text() );
    // pJustify->setValue( pLabel->getTextHAlign() );
    // pAlign->setValue( pLabel->getTextVAlign() );
*/
}


