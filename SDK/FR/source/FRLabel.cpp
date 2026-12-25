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

void FRLabel::setText( const QString &s )                   
{
    stringText = s;
    if ( !pObject ) return;

    QLabel *pLabel = (QLabel*)pObject;
    pLabel->setText( stringText );
    emit signalChangedText( stringText );
}                                                              

void FRLabel::setAlignment( Qt::Alignment n )      
{
    nAlignment = n;
    if ( !pObject ) return;

    QLabel *pLabel = (QLabel*)pObject;
    pLabel->setAlignment( nAlignment );
    emit signalChangedAlignment( nAlignment );
}                                                              

void FRLabel::setPixmap( const QPixmap &t )
{
    pixmap = t;
    if ( !pObject ) return;

    QLabel *pLabel = (QLabel*)pObject;
    pLabel->setPixmap( pixmap );
    if ( pixmap.isNull() )
        pLabel->setText( stringText );
    emit signalChangedPixmap( pixmap );
}

void FRLabel::setScaledContents( bool b )
{
    bScaledContents = b;
    if ( !pObject ) return;

    QLabel *pLabel = (QLabel*)pObject;
    pLabel->setScaledContents( bScaledContents );
    emit signalChangedScaledContents( bScaledContents );
}

void FRLabel::setTextFormat( Qt::TextFormat n ) 
{
    nTextFormat = n;
    if ( !pObject ) return;

    QLabel *pLabel = (QLabel*)pObject;
    pLabel->setTextFormat( nTextFormat );
    emit signalChangedTextFormat( nTextFormat );
}

void FRLabel::setWordWrap( bool b )
{
    bWordWrap = b;
    if ( !pObject ) return;

    QLabel *pLabel = (QLabel*)pObject;
    pLabel->setWordWrap( bWordWrap );
    emit signalChangedWordWrap( bWordWrap );
}

QPixmap FRLabel::getIcon()
{
    return QPixmap( ":FR/Label" );
}

AWDataWidget *FRLabel::getObjectWidget( QWidget *pWidgetParent )
{
    AWDataWidget *p = FRWidget::getObjectWidget( pWidgetParent );

    p->insertTab( 1, new FRLabelPropWidget( this, p, Qt::Vertical, true ), tr("Label") );

    p->setCurrentIndex( 0 );

    return p;
}

AWPropWidget *FRLabel::getPropWidget( QWidget *pWidgetParent )
{
    AWPropWidget *pPropWidget = FRWidget::getPropWidget( pWidgetParent );

    pPropWidget->insertWidget( 1, tr("Label"), new FRLabelPropWidget( this, pPropWidget, Qt::Vertical, true ) );

    return pPropWidget;

}

QDomElement FRLabel::doSave( QDomDocument *pdomDoc, QDomElement *pdomElemParent )
{
    QDomElement domElemThis = FRWidget::doSave( pdomDoc, pdomElemParent );

    domElemThis.setAttribute( "Text", stringText );
    domElemThis.setAttribute( "Alignment", nAlignment );
    domElemThis.setAttribute( "ScaledContents", bScaledContents );
    domElemThis.setAttribute( "TextFormat", nTextFormat );
    domElemThis.setAttribute( "WordWrap", bWordWrap );
    if ( !pixmap.isNull() )
    {
        ulong nBytesCompressed = 0;
        QString stringEncodedImage = CBDPersistUtility::getEncodedImage( pixmap.toImage(), &nBytesCompressed );
        domElemThis.setAttribute( "BitmapSize", QString::number( nBytesCompressed ) );
        domElemThis.setAttribute( "Bitmap", stringEncodedImage );
    }

    return domElemThis;
}

bool FRLabel::doLoad( QDomElement *pdomElemThis )
{
    FRWidget::doLoad( pdomElemThis );

    QString stringAttribute;

    stringText      = pdomElemThis->attribute( "Text", "" );
    nAlignment      = (Qt::Alignment)(pdomElemThis->attribute( "Alignment", QString::number( Qt::AlignCenter ) ).toInt());
    bScaledContents = pdomElemThis->attribute( "ScaledContents", "0" ).toInt();
    nTextFormat     = (Qt::TextFormat)(pdomElemThis->attribute( "TextFormat", QString::number( Qt::PlainText ) ).toInt());
    bWordWrap       = pdomElemThis->attribute( "WordWrap", "0" ).toInt();

    ulong nBytesCompressed = pdomElemThis->attribute( "BitmapSize", "0" ).toULong();
    if ( nBytesCompressed )
    { 
        QString stringAttribute = pdomElemThis->attribute( "Bitmap" );
        if ( stringAttribute.isNull() ) 
            pixmap = QPixmap();
        else 
            pixmap = QPixmap::fromImage( CBDPersistUtility::getDecodedImage( stringAttribute, nBytesCompressed ) );
    }

    return true;
}

void FRLabel::doCreateObject( FRFormEditorCanvas *pParent )
{
    Q_ASSERT( !pObject );
    QLabel *pLabel = new QLabel( pParent );
    pObject = pLabel;

    pLabel->setText( getText() );
    pLabel->setAlignment( getAlignment() );
    pLabel->setTextFormat( getTextFormat() );
    pLabel->setWordWrap( getWordWrap() );
    pLabel->setScaledContents( getScaledContents() );
    if ( !getPixmap().isNull() ) pLabel->setPixmap( getPixmap() );

    doPostCreateObject( pParent );
}

void FRLabel::slotText( const QString &s )
{
    if ( s == getText() ) return;
    setText( s );
    setModified();
}

void FRLabel::slotAlignment( Qt::Alignment n )
{
    if ( n == getAlignment() ) return;
    setAlignment( n );
    setModified();
}

void FRLabel::slotScaledContents( bool b )
{
    if ( b == bScaledContents ) return;
    setScaledContents( b );
    setModified();
}

void FRLabel::slotPixmap( const QPixmap &t )
{
    if ( CBD::isPixmapEqual( t, getPixmap() ) ) return;
    setPixmap( t );
    setModified();
}

void FRLabel::slotTextFormat( Qt::TextFormat n )
{
    if ( n == nTextFormat ) return;
    setTextFormat( n );
    setModified();
}

void FRLabel::slotWordWrap( bool b )
{
    if ( b == bWordWrap ) return;
    setWordWrap( b );
    setModified();
}


/***********************************************************************************************
 *
 ***********************************************************************************************/
FRLabelPropWidget::FRLabelPropWidget( FRLabel *p, QWidget *pParent, Qt::Orientation n, bool bComboText )
    : QWidget( pParent )
{
    pLabel = p;

    QGridLayout *pLayoutTop = new QGridLayout( this );

    int nRow = 0;
    pLineEditText = new QLineEdit( pLabel->getText(), this );
    pLayoutTop->addWidget( new QLabel( tr( "Text:" ), this ), nRow, 0 );
    pLayoutTop->addWidget( pLineEditText, nRow, 1 );
    connect( pLineEditText, SIGNAL(textEdited(const QString &)), pLabel, SLOT(slotText(const QString &)) );
    connect( pLabel, SIGNAL(signalChangedText(const QString &)), SLOT(slotText(const QString &)) );

    nRow++;
    pAlign = new WTextAlignWidget( pLabel->getAlignment(), this, n, bComboText );
    pLayoutTop->addWidget( new QLabel( tr( "Align:" ), this ), nRow, 0 );
    pLayoutTop->addWidget( pAlign, nRow, 1 );
    connect( pAlign, SIGNAL(signalChanged(Qt::Alignment)), pLabel, SLOT(slotAlignment(Qt::Alignment)) );
    connect( pLabel, SIGNAL(signalChangedAlignment(Qt::Alignment)), SLOT(slotAlignment(Qt::Alignment)) );

    nRow++;
    {
        QHBoxLayout *pLayout = new QHBoxLayout();
        pLayout->addWidget( new QLabel( tr( "Pixmap:" ), this ) );
        pLayoutTop->addLayout( pLayout, nRow, 0 );

        pLayout = new QHBoxLayout();
        pPixmap = new WBitmapButton( pLabel->getPixmap(), this );
        pLayout->addWidget( pPixmap );
        connect( pPixmap, SIGNAL(signalChanged(const QPixmap&)), pLabel, SLOT(slotPixmap(const QPixmap&)) );
        connect( pLabel, SIGNAL(signalChangedPixmap(const QPixmap&)), this, SLOT(slotPixmap(const QPixmap&)) );

        pScaledContents = new QCheckBox( this );
        pScaledContents->setChecked( pLabel->getScaledContents() );
        pLayout->addWidget( new QLabel( tr( "Scaled:" ), this ) );
        pLayout->addWidget( pScaledContents );
        pLayoutTop->addLayout( pLayout, nRow, 1 );
        connect( pScaledContents, SIGNAL(clicked(bool)), pLabel, SLOT(slotScaledContents(bool)) );
        connect( pLabel, SIGNAL(signalChangedScaledContents(bool)), this, SLOT(slotScaledContents(bool)) );
    }

    nRow++;
    {
        QHBoxLayout *pLayout = new QHBoxLayout();
        pLayout->addWidget( new QLabel( tr( "Text Format:" ), this ) );
        pLayoutTop->addLayout( pLayout, nRow, 0 );

        pLayout = new QHBoxLayout();
        pTextFormat = new QComboBox( this );
        pTextFormat->addItem( tr("Plain"), (int)Qt::PlainText );
        pTextFormat->addItem( tr("Rich"), (int)Qt::RichText );
        pTextFormat->addItem( tr("Auto"), (int)Qt::AutoText );
        pTextFormat->addItem( tr("Markdown"), (int)Qt::MarkdownText );
        pTextFormat->setCurrentIndex( pTextFormat->findData( int(pLabel->getTextFormat()), int(Qt::UserRole) ) );
        pLayout->addWidget( pTextFormat );
        connect( pTextFormat, SIGNAL(currentIndexChanged(int)), SLOT(slotTextFormatSelected(int)) );

        pWordWrap = new QCheckBox( this );
        pWordWrap->setChecked( pLabel->getWordWrap() );
        pLayout->addWidget( new QLabel( tr( "Word Wrap:" ), this ) );
        pLayout->addWidget( pWordWrap );
        pLayoutTop->addLayout( pLayout, nRow, 1 );
        connect( pWordWrap, SIGNAL(clicked(bool)), pLabel, SLOT(slotWordWrap(bool)) );
        connect( pLabel, SIGNAL(signalChangedWordWrap(bool)), this, SLOT(slotWordWrap(bool)) );
    }

    nRow++;
    pLayoutTop->setRowStretch( nRow, 10 );
    pLayoutTop->setColumnStretch( 2, 10 );
}

void FRLabelPropWidget::slotText( const QString &s )
{
    if ( s == pLineEditText->text() ) return; // avoid glitching the text editing
    pLineEditText->setText( s );
}

void FRLabelPropWidget::slotAlignment( Qt::Alignment n )
{
    if ( n == pAlign->getAlignment() ) return;
    pAlign->setAlignment( n );
}

void FRLabelPropWidget::slotPixmap( const QPixmap &t )
{
    if ( CBD::isPixmapEqual( t, pPixmap->getPixmap() ) ) return;
    pPixmap->setPixmap( t );
}

void FRLabelPropWidget::slotScaledContents( bool b )
{
    if ( b == pScaledContents->isChecked() ) return;
    pScaledContents->setChecked( b );
}

void FRLabelPropWidget::slotTextFormat( Qt::TextFormat n )
{
    Qt::TextFormat nTextFormat = Qt::TextFormat(pTextFormat->currentData( Qt::UserRole ).toInt());
    if ( n == nTextFormat ) return;
    pTextFormat->setCurrentIndex( pTextFormat->findData( int(n), int(Qt::UserRole) ) );
}

void FRLabelPropWidget::slotWordWrap( bool b )
{
    if ( b == pWordWrap->isChecked() ) return;
    pWordWrap->setChecked( b );
}

void FRLabelPropWidget::slotTextFormatSelected( int nIndex )
{
    if ( pTextFormat->itemData( nIndex ).isNull() ) return;
    Qt::TextFormat n = Qt::TextFormat(pTextFormat->itemData( nIndex ).toInt());
    pLabel->setTextFormat( n );
}


