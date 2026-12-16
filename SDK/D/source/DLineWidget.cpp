#include "LibInfo.h"
#include "DLineWidget.h"

#include <W.h>
#include <WLineEndComboBox.h>
#include <WText.h>
#include <WBrush.h>
#include <WPen.h>

//
//
//
DLineTextWidget::DLineTextWidget( DLine *p, QWidget *pParent )
    : QWidget( pParent )
{
    pLine = p;

    QVBoxLayout *pLayoutTop = new QVBoxLayout( this );
    QFormLayout *pLayout    = new QFormLayout();

    pDisplay = new QComboBox( this );
    pDisplay->addItem( "Name", (int)DLine::TextDisplayName );
    pDisplay->addItem( "Code", (int)DLine::TextDisplayCode );
    pDisplay->addItem( "Comment", (int)DLine::TextDisplayComment );
    pDisplay->addItem( "None", (int)DLine::TextDisplayNone );
    WSetComboBox( pDisplay, pLine->getTextDisplay() );
    pLayout->addRow( tr( "Label:" ), pDisplay );
    connect( pDisplay, SIGNAL(currentIndexChanged(int)), pLine, SLOT(slotTextDisplay(int)) );

    pLayoutTop->addLayout( pLayout );
    pLayoutTop->addStretch( 10 );

    connect( pLine, SIGNAL(signalModified()), SLOT(slotModified()) );
}

void DLineTextWidget::slotModified()
{
    WSetComboBox( pDisplay, pLine->getTextDisplay() );
}

//
//
//
DLineConnectorWidget::DLineConnectorWidget( DLine *p, QWidget *pParent )
    : QWidget( pParent )
{
    pLine = p;
    QFormLayout *pLayoutTop = new QFormLayout( this );

    pComboBoxBegin = new WLineEndComboBox( pLine->getStyle( CBD::EOLBegin ), this );
    pComboBoxEnd = new WLineEndComboBox( pLine->getStyle( CBD::EOLEnd ), this );
    pCheckBoxBegin = new QCheckBox( tr("Truncate"), this );
    pCheckBoxBegin->setCheckState( pLine->isTruncate( CBD::EOLBegin ) ? Qt::Checked : Qt::Unchecked );
    pCheckBoxEnd = new QCheckBox( tr("Truncate"), this );
    pCheckBoxEnd->setCheckState( pLine->isTruncate( CBD::EOLEnd ) ? Qt::Checked : Qt::Unchecked );
    pLayoutTop->addRow( "Begin: ", pComboBoxBegin );
    pLayoutTop->addRow( "", pCheckBoxBegin );
    pLayoutTop->addRow( "End: ", pComboBoxEnd );
    pLayoutTop->addRow( "", pCheckBoxEnd );

    connect( pComboBoxBegin, SIGNAL(signalChanged(W::WLineEndStyles)), pLine, SLOT(slotStyleBegin(W::WLineEndStyles)) );
    connect( pComboBoxEnd, SIGNAL(signalChanged(W::WLineEndStyles)), pLine, SLOT(slotStyleEnd(W::WLineEndStyles)) );
#if (QT_VERSION >= QT_VERSION_CHECK(6, 7, 0))
    connect( pCheckBoxBegin, SIGNAL(checkStateChanged(Qt::CheckState)), pLine, SLOT(slotTruncateBegin(Qt::CheckState)) );
    connect( pCheckBoxEnd, SIGNAL(checkStateChanged(Qt::CheckState)), pLine, SLOT(slotTruncateEnd(Qt::CheckState)) );
#else
    connect( pCheckBoxBegin, SIGNAL(stateChanged(int)), pLine, SLOT(slotTruncateBegin(int)) );
    connect( pCheckBoxEnd, SIGNAL(stateChanged(int)), pLine, SLOT(slotTruncateEnd(int)) );
#endif
    connect( pLine, SIGNAL(signalModified()), SLOT(slotModified()) );
}

void DLineConnectorWidget::slotModified()
{
    pComboBoxBegin->setValue( pLine->getStyle( CBD::EOLBegin ) );
    pCheckBoxBegin->setChecked( pLine->isTruncate( CBD::EOLBegin ) );
    pComboBoxEnd->setValue( pLine->getStyle( CBD::EOLEnd ) );
    pCheckBoxEnd->setChecked( pLine->isTruncate( CBD::EOLEnd ) );
}

//
//
//
DLineWidget::DLineWidget( DLine *pLine, QWidget *pParent )
    : QWidget( pParent )
{
    QHBoxLayout *pLayoutTop = new QHBoxLayout( this );

    // text
    {
        QGroupBox *     pGroup  = new QGroupBox( tr("Text"), this );
        QHBoxLayout *   pLayout = new QHBoxLayout( pGroup );
        pLayout->addWidget( new DLineTextWidget( pLine, pGroup ) );
        pLayoutTop->addWidget( pGroup );
    }

    // connector
    {
        QGroupBox *     pGroup  = new QGroupBox( tr("Connector"), this );
        QHBoxLayout *   pLayout = new QHBoxLayout( pGroup );
        pLayout->addWidget( new DLineConnectorWidget( pLine, pGroup ) );
        pLayoutTop->addWidget( pGroup );
    }

    // font
    {
        QGroupBox *     pGroup      = new QGroupBox( tr("Font"), this );
        QHBoxLayout *   pLayout     = new QHBoxLayout( pGroup );
        WTextPanel *    pTextPanel  = new WTextPanel( pLine->getText(), pGroup );
        connect( pTextPanel, SIGNAL(signalChanged(const CBD::CBDText &)), pLine, SLOT(slotText(const CBD::CBDText &)) );
        connect( pLine, SIGNAL(signalChanged(const CBD::CBDText &)), pTextPanel, SLOT(slotRefresh(const CBD::CBDText &)) );
        pLayout->addWidget( pTextPanel );
        pLayoutTop->addWidget( pGroup );
    }
    // pen
    {
        QGroupBox *     pGroup      = new QGroupBox( tr("Pen"), this );
        QHBoxLayout *   pLayout     = new QHBoxLayout( pGroup );
        WPenPanel *     pPenPanel   = new WPenPanel( pLine->getPen(), pGroup );
        connect( pPenPanel, SIGNAL(signalChanged(const QPen &)), pLine, SLOT(slotPen(const QPen &)) );
        connect( pLine, SIGNAL(signalChanged(const QPen &)), pPenPanel, SLOT(slotRefresh(const QPen &)) );
        pLayout->addWidget( pPenPanel );
        pLayoutTop->addWidget( pGroup );
    }
}























