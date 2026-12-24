/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Euphemia codebase.
 * [placeholder]
 *
 */

#include "LibInfo.h"

#include <CBD.h>

#include "WBitmapButton.h"

WBitmapButton::WBitmapButton( const QPixmap &pm, QWidget *pParent )
    : QWidget( pParent )
{
    pixmap = pm;

    setMaximumSize( QSize( 48, 48 ) );
}

WBitmapButton::~WBitmapButton()
{
}

void WBitmapButton::setPixmap( const QPixmap &t  )
{
    if ( CBD::isPixmapEqual( t, pixmap ) ) return;
    pixmap = t;
    update();
    emit signalChanged( pixmap );
}

void WBitmapButton::paintEvent( QPaintEvent *pEvent )
{
    Q_UNUSED(pEvent);

    QPainter painter( this );
    if ( !pixmap.isNull() )
        painter.drawPixmap( QPoint( 0, 0 ), pixmap.scaled( width(), height() ) );
    painter.drawRoundedRect( QRect( 1, 1, width() - 1, height() - 1 ), 4, 4 );
}

void WBitmapButton::mouseDoubleClickEvent( QMouseEvent *pEvent )
{
    Q_UNUSED(pEvent);

    if ( !pixmap.isNull() )
    {
        QMessageBox::StandardButton nReply = QMessageBox::question( this, tr("Pixmap"), tr("Clear pixmap?"), QMessageBox::Yes | QMessageBox::No );
        if ( nReply == QMessageBox::Yes ) 
        {
            setPixmap( QPixmap() );
            return;
        } 
    }

    QFileDialog fileDialog( nullptr );
    fileDialog.setAcceptMode( QFileDialog::AcceptOpen );
    fileDialog.setNameFilter("Bitmap files (*.png *.xpm *.jpg)");
    fileDialog.setWindowTitle(tr("Select Bitmap..."));

    if ( fileDialog.exec() != QDialog::Accepted ) return;

    QString stringFileName = fileDialog.selectedFiles().constFirst();
    QPixmap pixmap;
    bool b = pixmap.load( stringFileName );
    if ( !b ) return;

    setPixmap( pixmap );
}

