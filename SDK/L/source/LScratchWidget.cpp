/*
 * Copyright 2020-2026, Peter Harvey <pharvey@codebydesign.com>
 * All rights reserved.
 *
 * This file is part of the Blue codebase.
 * [placeholder]
 *
 */

#include "LibInfo.h"
#include "LScratchWidget.h"

EScratchSwatch::EScratchSwatch( QWidget *pParent )
    : QWidget( pParent )
{
}

void EScratchSwatch::setImage( const QImage &i )
{
    image = i;
    update();
}

void EScratchSwatch::paintEvent( QPaintEvent *pEvent )
{
    Q_UNUSED(pEvent);

    if ( image.isNull() ) return;
    QPainter painter( this );
    painter.fillRect( rect(), QBrush( QImage( ":W/Transparent" ) ) );
    painter.drawImage( QRect( 0, 0, rect().width(), rect().height() ), image );
}

LScratchWidget::LScratchWidget( QWidget *pParent )
    : QWidget( pParent )
{
    QVBoxLayout *pLayoutTop = new QVBoxLayout( this );

    // main
    {
        QHBoxLayout *pLayoutMain = new QHBoxLayout();

        pSwatch  = new EScratchSwatch( this );
        pSlider  = new QSlider( Qt::Vertical, this );
        pSlider->setMinimum( 0 );
        pSlider->setMaximum( 0 );

        pLayoutMain->addWidget( pSwatch );
        pLayoutMain->addWidget( pSlider );

        pLayoutTop->addLayout( pLayoutMain );

        connect( pSlider, SIGNAL(valueChanged(int)), SLOT(slotSlider(int)) );
    }

    // tool bar
    {
        QHBoxLayout *pLayoutToolBar = new QHBoxLayout();
        pAdd       = new QToolButton( this );
        pRemove    = new QToolButton( this );
        pPaste     = new QToolButton( this );

        pAdd->setText( "+" );
        pRemove->setText( "-" );
        pPaste->setIcon( QIcon( ":W/paste" ) );

        pAdd->setEnabled( false );
        pRemove->setEnabled( false );
        pPaste->setEnabled( false );

        pLayoutToolBar->addWidget( pAdd );
        pLayoutToolBar->addWidget( pRemove );
        pLayoutToolBar->addWidget( pPaste );
        pLayoutToolBar->addStretch( 10 );

        pLayoutTop->addLayout( pLayoutToolBar );

        connect( pAdd, SIGNAL(clicked()), SIGNAL(signalAdd()) );
        connect( pRemove, SIGNAL(clicked()), SLOT(slotRemove()) );
        connect( pPaste, SIGNAL(clicked()), SLOT(slotPaste()) );
    }
}

void LScratchWidget::setMax( int n )
{
    if ( n < 1 ) return;
    if ( n > 100 ) n = 100;
    nMax = n;
}

void LScratchWidget::doAppend( const QImage &image )
{
    vectorImages.append( image );
    vectorData.append( image );
    if ( vectorImages.count() > 1 )
    {
        pSlider->setMaximum( pSlider->maximum() + 1 );
        pSlider->setValue( pSlider->maximum() );
    }
    else
    {
        pRemove->setEnabled( true );
        pPaste->setEnabled( true );
    }
    pSwatch->setImage( image );
    setPasteIcon( vectorData.count() - 1);
}

void LScratchWidget::doAppend( const QString &s,  const QImage &image )
{
    vectorImages.append( image );
    vectorData.append( s );
    if ( vectorImages.count() > 1 )
    {
        pSlider->setMaximum( pSlider->maximum() + 1 );
        pSlider->setValue( pSlider->maximum() );
    }
    else
    {
        pRemove->setEnabled( true );
        pPaste->setEnabled( true );
    }
    pSwatch->setImage( image );
    setPasteIcon( vectorData.count() - 1);
}

void LScratchWidget::doClear()
{
    vectorImages.clear();
    vectorData.clear();
    pSlider->setMaximum( 0 );
    pRemove->setEnabled( false );
    pPaste->setEnabled( false );
    pSwatch->setImage( QImage() );
    pPaste->setIcon( QIcon( ":W/paste" ) );
}

void LScratchWidget::doEnableAdd( bool b )
{
    pAdd->setEnabled( b );
}

void LScratchWidget::setPasteIcon( int n )
{
    Q_ASSERT( n < vectorData.count() );

    if ( vectorData.at( n ).typeName() == QString( "QString" ) )
        return pPaste->setIcon( QIcon( ":DR/Draw" ) );

    if ( vectorData.at( n ).typeName() == QString( "QImage" ) )
        return pPaste->setIcon( QIcon( ":PA/Paint" ) );

    pPaste->setIcon( QIcon( ":W/paste" ) );
}

void LScratchWidget::slotSlider( int n )
{
    if ( n >= vectorImages.count() ) return;
    pSwatch->setImage( vectorImages.at( n ) );
    setPasteIcon( n );
}

void LScratchWidget::slotRemove()
{
    // must have an image to remove
    Q_ASSERT( vectorImages.count() );

    // current index
    int n = pSlider->value();
    Q_ASSERT( n < vectorImages.count() );

    // remove image
    vectorImages.remove( n );
    vectorData.remove( n );

    // sync interface
    if ( vectorImages.count() )
    {
        pSlider->setMaximum( vectorImages.count() - 1 );
        pSwatch->setImage( vectorImages.at( pSlider->value() ) );
        setPasteIcon( pSlider->value() );
    }
    else
    {
        doClear();
    }
}

void LScratchWidget::slotPaste()
{
    // must have an image to paste
    Q_ASSERT( vectorImages.count() );

    // current index
    int n = pSlider->value();
    Q_ASSERT( n < vectorImages.count() );

    // tell folks that care
    emit signalPaste( vectorData.at( n ) );
}


