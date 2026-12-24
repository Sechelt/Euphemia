/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Blue codebase.
 * [placeholder]
 *
 */

#include "LibInfo.h"
#include "AWScratchWidget.h"

AWScratchSwatch::AWScratchSwatch( QWidget *pParent )
    : QWidget( pParent )
{
}

void AWScratchSwatch::setImage( const QImage &i )
{
    image = i;
    update();
}

void AWScratchSwatch::paintEvent( QPaintEvent *pEvent )
{
    Q_UNUSED(pEvent);

    if ( image.isNull() ) return;
    QPainter painter( this );
    painter.fillRect( rect(), QBrush( QImage( ":W/Transparent" ) ) );
    painter.drawImage( QRect( 0, 0, rect().width(), rect().height() ), image );
}

AWScratchWidget::AWScratchWidget( QWidget *pParent )
    : QWidget( pParent )
{
    QVBoxLayout *pLayoutTop = new QVBoxLayout( this );

    // main
    {
        QHBoxLayout *pLayoutMain = new QHBoxLayout();

        pSwatch  = new AWScratchSwatch( this );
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

void AWScratchWidget::setMax( int n )
{
    if ( n < 1 ) return;
    if ( n > 100 ) n = 100;
    nMax = n;
}

void AWScratchWidget::doAppend( const QImage &image, const QIcon &icon )
{
    vectorImages.append( image );
    vectorData.append( image );
    vectorIcons.append( icon );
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

void AWScratchWidget::doAppend( const QString &s,  const QImage &image, const QIcon &icon  )
{
    vectorImages.append( image );
    vectorData.append( s );
    vectorIcons.append( icon );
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

void AWScratchWidget::doClear()
{
    vectorImages.clear();
    vectorData.clear();
    vectorIcons.clear();
    pSlider->setMaximum( 0 );
    pRemove->setEnabled( false );
    pPaste->setEnabled( false );
    pSwatch->setImage( QImage() );
    pPaste->setIcon( QIcon( ":W/paste" ) );
}

void AWScratchWidget::doEnableAdd( bool b )
{
    pAdd->setEnabled( b );
}

void AWScratchWidget::setPasteIcon( int n )
{
    Q_ASSERT( n < vectorIcons.count() );
    return pPaste->setIcon( vectorIcons.at( n ) );
}

void AWScratchWidget::slotSlider( int n )
{
    if ( n >= vectorImages.count() ) return;
    pSwatch->setImage( vectorImages.at( n ) );
    setPasteIcon( n );
}

void AWScratchWidget::slotRemove()
{
    // must have an image to remove
    Q_ASSERT( vectorImages.count() );

    // current index
    int n = pSlider->value();
    Q_ASSERT( n < vectorImages.count() );

    // remove image
    vectorImages.remove( n );
    vectorData.remove( n );
    vectorIcons.remove( n );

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

void AWScratchWidget::slotPaste()
{
    // must have an image to paste
    Q_ASSERT( vectorImages.count() );

    // current index
    int n = pSlider->value();
    Q_ASSERT( n < vectorImages.count() );

    // tell folks that care
    emit signalPaste( vectorData.at( n ) );
}


