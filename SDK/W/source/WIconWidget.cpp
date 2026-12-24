/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Euphemia codebase.
 * [placeholder]
 *
 */

#include "LibInfo.h"
#include "WIconWidget.h"

WIconWidget::WIconWidget( const QString &stringText, const QPixmap &pixmapIcon, QWidget *pWidget, const QString &stringTip )
    : QWidget( pWidget )
{
    bSelected = false;

    setAutoFillBackground( true );

    QGridLayout *pLayout = new QGridLayout( this );
    pLabelIcon  = new QLabel( this );
    pLabelText  = new QLabel( this );
    pLabelIcon->setPixmap( pixmapIcon );
    pLabelText->setText( stringText );
    pLayout->addWidget( pLabelIcon, 0, 0, Qt::AlignHCenter );
    pLayout->addWidget( pLabelText, 1, 0, Qt::AlignHCenter );
    setToolTip( stringTip );
}

WIconWidget::~WIconWidget()
{
}

void WIconWidget::setSelected( bool b )
{
    if ( bSelected == b ) return;

    if ( b ) setBackgroundRole( QPalette::Highlight );
    else setBackgroundRole( QPalette::NoRole );
    bSelected = b;
}

void WIconWidget::mousePressEvent( QMouseEvent *pMouseEvent )
{
    if ( pMouseEvent->button() == Qt::LeftButton )
    {
        // so someone could call our setSelected() if they want...
        emit signalClicked( this );

        // initiate drag...
        // create mime - we default here to Class (as in class name)
        QMimeData *pMime = new QMimeData();
        pMime->setData( "application/vnd.CBD.Class", pLabelText->text().toUtf8() );        
        // create drag
        QDrag *pDrag = new QDrag( this );
        pDrag->setPixmap( pLabelIcon->pixmap( (Qt::ReturnByValueConstant)0 ) );
        pDrag->setMimeData( pMime );
        pDrag->exec( Qt::CopyAction, Qt::CopyAction );
        return;
    }

    QWidget::mousePressEvent( pMouseEvent );
}


