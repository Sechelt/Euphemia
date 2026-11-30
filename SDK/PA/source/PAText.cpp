/*
 * Copyright 2020-2026, Peter Harvey <pharvey@codebydesign.com>
 * All rights reserved.
 *
 * This file is part of the Blue codebase.
 * [placeholder]
 *
 */

#include "LibInfo.h"
#include "PAText.h"

// #include <SSettings.h>

#include "PAPaint.h"

PAText::PAText( PAPaint *pLayer )
    : PARectangle( pLayer )
{
    pSetting = (PASText*)g_SSettings->getSetting( "PASText" ); Q_ASSERT(pSetting);
    slotRefresh();
    connect( pSetting, SIGNAL(signalChanged()), SLOT(slotRefresh()) );
}

// this removes the auto commit
void PAText::doRelease( PMouseEvent *pEvent )
{
    Q_UNUSED( pEvent );

    if ( pEvent->button() != Qt::LeftButton ) return;

    switch ( nState )
    {
    case StateIdle:
        break;
    case StateDraw:
        doManipulateState();
        break;
    case StateManipulate:
        pHandle = nullptr;
        break;
    }
}

// paint - but without the rect
void PAText::doCommit()
{
    Q_ASSERT( nState == StateDraw || nState == StateManipulate );

    emit signalPreCommit();

    QPainter painter( pLayer->getImageRef());
    painter.setRenderHint( QPainter::Antialiasing, nAntialiasing );    
    painter.setRenderHint( QPainter::TextAntialiasing, nTextAntialiasing );    
    painter.setRenderHint( QPainter::SmoothPixmapTransform, nSmoothPixmapTransform );    
    painter.setRenderHint( QPainter::LosslessImageRendering, nLosslessImageRendering );    

    // apply context
    painter.setPen( textFormat.color );
    painter.setBrush( textFormat.brush );
    painter.setFont( textFormat.font );

    // fill background
    QRectF rectBackground = painter.boundingRect( r, textFormat.nHAlign | textFormat.nVAlign | Qt::TextWordWrap, stringText );
    QRectF rectIntersected = r.intersected( rectBackground.toRect() );
    painter.fillRect( rectIntersected, textFormat.brush );

    // draw shape
    painter.drawText( rectIntersected, textFormat.nHAlign | textFormat.nVAlign | Qt::TextWordWrap, stringText );

    emit signalCommitted();

    //
    doIdleState();
}

void PAText::doPaint( QPainter *pPainter, bool )
{
    if ( nState == StateIdle ) return;

    // temp outline of rect area
    {
        pPainter->setPen( QPen( Qt::white ) );
        pPainter->drawRect( r.normalized() );                         

        pPainter->setPen( QPen( Qt::DashLine ) );
        pPainter->drawRect( r.normalized() );                         
    }

    // apply context
    pPainter->setPen( textFormat.color );
    pPainter->setBrush( textFormat.brush );
    pPainter->setFont( textFormat.font );

    // fill background
    QRectF rectBackground = pPainter->boundingRect( r, textFormat.nHAlign | textFormat.nVAlign | Qt::TextWordWrap, stringText );
    QRectF rectIntersected = r.intersected( rectBackground.toRect() );
    pPainter->fillRect( rectIntersected, textFormat.brush );

    // draw shape
    pPainter->drawText( rectIntersected, textFormat.nHAlign | textFormat.nVAlign | Qt::TextWordWrap, stringText );
}

void PAText::slotRefresh()
{
    stringText = pSetting->getText();
    textFormat = pSetting->getTextFormat();
    update();
}

/****************************************************************
 * PASText
 ****************************************************************/
PASText::PASText()
{
    pSettingTextFormat = (SText*)g_SSettings->getSetting( "SText" ); Q_ASSERT( pSettingTextFormat );
    connect( pSettingTextFormat, SIGNAL(signalChanged()), SIGNAL(signalChanged()) );
    connect( pSettingTextFormat, SIGNAL(signalSync()), SIGNAL(signalSync()) );
}

void PASText::setText( const QString &t )
{
    if ( t == stringText ) return;
    stringText = t;
    stringText2 = t;
    emit signalChanged();
}

void PASText::setTextFormat( CBD::CBDText &t )
{
    pSettingTextFormat->setValue( t );
}


void PASText::setSelectedText( const QString &t )
{
    if ( t == stringText ) return;
    stringText = t;
    emit signalSync();
}

void PASText::setSelectedTextFormat( const CBD::CBDText &t )
{
    pSettingTextFormat->setSelected( t );
}

QWidget *PASText::getButton( QWidget *pParent )
{
    return new PASTextButton( pParent );
}

QWidget *PASText::getToolBar( QWidget *pParent )
{
    return new PASTextToolBar( pParent );
}

QWidget *PASText::getPanel( QWidget *pParent )
{
    return new PASTextPanel( pParent );
}

QWidget *PASText::getSwatch( QWidget *pParent )
{
    return pSettingTextFormat->getSwatch( pParent );
}

QWidget *PASText::getAdditionalPanels( QWidget *pParent )
{
    return pSettingTextFormat->getAdditionalPanels( pParent );
}

void PASText::doDialog( QWidget *pParent )
{
    SDialog dialog( pParent, metaObject()->className(), tr("Text"), getPanelDialog( nullptr ) );
    dialog.exec();
}

void PASText::doReset()
{
    stringText = stringText2;
    // we have to do this even thought SText may have done this for us 
    // this is because SText could have done it before we set stringText here 
    emit signalSync(); 
}

void PASText::doSave( QDomDocument *pdomDoc, QDomElement *pdomElemParent )
{
    QDomElement domElemThis = pdomDoc->createElement( "PASText" );

    domElemThis.setAttribute( "Text", stringText );

    pdomElemParent->appendChild( domElemThis );
}

void PASText::doLoad( QDomElement *pdomElemThis )
{
    stringText = pdomElemThis->attribute( "Text", "" );
}

/****************************************************************
 * PASTextButton
 ****************************************************************/
PASTextButton::PASTextButton( QWidget *pParent )
    : STextButton( pParent )
{
    setObjectName( "PASTextButton" );
}

void PASTextButton::slotClicked()
{
    // panel + swatch
    QWidget *pWidget = new QWidget();
    QVBoxLayout *pLayout = new QVBoxLayout( pWidget );
    pLayout->addWidget( new PASTextPanel( pWidget ), 2 );
    pLayout->addWidget( new STextSwatch( pWidget, "Hello world" ), 10 );
    SDialog dialog( this, "PASText", "Text", pWidget );
    dialog.exec();
}

/****************************************************************
 * PASTextToolBar
 ****************************************************************/
PASTextToolBar::PASTextToolBar( QWidget *pParent )
    : QWidget( pParent )
{
    setObjectName( "PASTextToolBar" );

    pSetting = (PASText*)g_SSettings->getSetting( "PASText" ); Q_ASSERT( pSetting );

    QHBoxLayout *pLayout = new QHBoxLayout( this );

    pLayout->addWidget( new QLabel( tr("Text:"), this ) );

    {
        pLineEdit = new QLineEdit( this );
        pLineEdit->setText( pSetting->getText() );
        connect( pLineEdit, SIGNAL(textChanged(const QString &)), SLOT(slotTextChanged(const QString &)) );
        pLayout->addWidget( pLineEdit );
    }

    {
        pMore = new QToolButton( this );
        pMore->setToolTip( tr("more") );
        pMore->setText( ":" );
        connect( pMore, SIGNAL(clicked()), SLOT(slotMore()) );

        QMenu *pMenu = new QMenu( pMore );
        QWidget *pPopUp = pSetting->getPanelPopUp( pMenu );
        if ( pPopUp )
        {
            // add popup arrow to invoke panel as a popup window
            QWidgetAction *pWidgetAction = new QWidgetAction( pMenu );
            pWidgetAction->setDefaultWidget( pPopUp );
            pMenu->addAction( pWidgetAction );
            pMore->setMenu( pMenu );
            pMore->setPopupMode( QToolButton::MenuButtonPopup );
        }
        else
            delete pMenu;

        pLayout->addWidget( pMore );
    }

    pLayout->addStretch( 11 );

    connect( pSetting, SIGNAL(signalChanged()), SLOT(slotRefresh()) );
    connect( pSetting, SIGNAL(signalSync()), SLOT(slotRefresh()) );
}

void PASTextToolBar::slotRefresh()
{
    pLineEdit->setText( pSetting->getText() );
}

void PASTextToolBar::slotTextChanged( const QString &t )
{
    pSetting->setText( t );
}

void PASTextToolBar::slotMore()
{
    QWidget *pWidget = new QWidget();
    QVBoxLayout *pLayout = new QVBoxLayout( pWidget );
    pLayout->addWidget( new PASTextPanel( pWidget ) );
    pLayout->addWidget( new STextSwatch( pWidget ) );
    SDialog dialog( this, "PASText", tr("Text"), pWidget );
    dialog.exec();
}

/****************************************************************
 * PASTextPanel
 ****************************************************************/
PASTextPanel::PASTextPanel( QWidget *pParent )
    : QWidget( pParent )
{
    pSetting = (PASText*)g_SSettings->getSetting( "PASText" ); Q_ASSERT( pSetting );

    QVBoxLayout *pLayoutRows = new QVBoxLayout( this );

    {
        QFormLayout *pLayout = new QFormLayout();
        pLineEdit = new QLineEdit( this );
        pLineEdit->setText( pSetting->getText() );
        connect( pLineEdit, SIGNAL(textChanged(const QString &)), SLOT(slotTextChanged(const QString &)) );
        pLayout->addRow( new QLabel( tr("Text:"), this ), pLineEdit );
        pLayoutRows->addLayout( pLayout );
    }

    pLayoutRows->addWidget( new STextPanel( pParent ) );

    connect( pSetting, SIGNAL(signalChanged()), SLOT(slotRefresh()) );
    connect( pSetting, SIGNAL(signalSync()), SLOT(slotRefresh()) );
}

void PASTextPanel::slotRefresh()
{
    pLineEdit->setText( pSetting->getText() );
}

void PASTextPanel::slotTextChanged( const QString &t )
{
    pSetting->setText( t );
}


