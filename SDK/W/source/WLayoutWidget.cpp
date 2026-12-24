/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Euphemia codebase.
 * [placeholder]
 *
 */

#include "LibInfo.h"
#include "WLayoutWidget.h"
#include "W.h"

#include "WSizeHintWidget.h"
#include "WMarginsWidget.h"
#include "WSizeConstraintsWidget.h"
#include "WStretchWidget.h"
#include "WSizeIncrementWidget.h"

WLayoutWidget::WLayoutWidget( QWidget *pParent, bool bToolBar )
    : QWidget( pParent )
{
    QLayout *pLayoutTop;

    if ( bToolBar )
    { 
        QHBoxLayout *p = new QHBoxLayout( this );
        pLayoutTop = p;
    }
    else
    {
        QVBoxLayout *p = new QVBoxLayout( this );
        pLayoutTop = p;
    }
    // size hint
    {
        QGroupBox *     pGroupBox    = new QGroupBox( tr("Size Hint"), this );
        QVBoxLayout *   pLayout      = new QVBoxLayout( pGroupBox );

        pSizeHintWidget = new WSizeHintWidget( QSizeF(), pGroupBox );
        pLayout->addWidget( pSizeHintWidget );

        pLayoutTop->addWidget( pGroupBox );

        connect( pSizeHintWidget, SIGNAL(signalChanged(const QSizeF &)), SIGNAL(signalChangedSizeHint(const QSizeF &)) );
    }
    // constraints
    {
        QGroupBox *     pGroupBox    = new QGroupBox( tr("Size Constraints"), this );
        QVBoxLayout *   pLayout      = new QVBoxLayout( pGroupBox );

        pSizeConstraintsWidget = new WSizeConstraintsWidget( QSizeF(), QSizeF(), pGroupBox );
        pLayout->addWidget( pSizeConstraintsWidget );

        pLayoutTop->addWidget( pGroupBox );

        connect( pSizeConstraintsWidget, SIGNAL(signalChanged(const QSizeF &,const QSizeF &)), SIGNAL(signalChangedSizeConstraints(const QSizeF &,const QSizeF &)) );
    }
    // margins
    {
        QGroupBox *     pGroupBox    = new QGroupBox( tr("Margins"), this );
        QVBoxLayout *   pLayout      = new QVBoxLayout( pGroupBox );

        pMarginsWidget = new WMarginsWidget( QMargins(), pGroupBox );
        pLayout->addWidget( pMarginsWidget );

        pLayoutTop->addWidget( pGroupBox );

        connect( pMarginsWidget, SIGNAL(signalChanged(const QMargins &)), SIGNAL(signalChangedMargins(const QMargins &)) );
    }
    // stretch
    {
        QGroupBox *     pGroupBox    = new QGroupBox( tr("Stretch"), this );
        QVBoxLayout *   pLayout      = new QVBoxLayout( pGroupBox );

        pStretchWidget = new WStretchWidget( QSize(), pGroupBox );
        pLayout->addWidget( pStretchWidget );

        pLayoutTop->addWidget( pGroupBox );

        connect( pStretchWidget, SIGNAL(signalChanged(const QSizeF &)), SIGNAL(signalChangedStretch(const QSizeF &)) );
    }
}

void WLayoutWidget::setSizeHint( const QSizeF &size )
{
    pSizeHintWidget->setValue( size );
}

void WLayoutWidget::setMargins( const QMargins &m )
{
    pMarginsWidget->setValue( m );
}

void WLayoutWidget::setSizeConstraints( const QSizeF &sizeMinimum, const QSizeF &sizeMaximum )
{
    pSizeConstraintsWidget->setMinimum( sizeMinimum );
    pSizeConstraintsWidget->setMaximum( sizeMaximum );
}

void WLayoutWidget::setStretch( const QSizeF &sizeStretch )
{
    pStretchWidget->setValue( sizeStretch );
}

QSizeF      WLayoutWidget::getSizeHint()               { return pSizeHintWidget->getValue();               }
QMargins    WLayoutWidget::getMargins()                { return pMarginsWidget->getValue();            }
QSizeF      WLayoutWidget::getSizeConstraintMinimum()  { return pSizeConstraintsWidget->getMinimum();  }
QSizeF      WLayoutWidget::getSizeConstraintMaximum()  { return pSizeConstraintsWidget->getMaximum();  }
QSizeF      WLayoutWidget::getStretch()                { return pStretchWidget->getValue();            }

void WLayoutWidget::slotSizeHint( const QSizeF &size )
{
    setSizeHint( size );
}

void WLayoutWidget::slotMargins( const QMargins &m )
{
    setMargins( m );
}

void WLayoutWidget::slotSizeConstraints( const QSizeF &sizeMinimum, const QSizeF &sizeMaximum )
{
    setSizeConstraints( sizeMinimum, sizeMaximum );
}

void WLayoutWidget::slotStretch( const QSizeF &sizeStretch )
{
    setStretch( sizeStretch );
}

/******************************************************************************************
 *
 ******************************************************************************************/
WLayoutWidgetInt::WLayoutWidgetInt( QWidget *pParent, bool bToolBar )
    : QWidget( pParent )
{
    QLayout *pLayoutTop;

    if ( bToolBar )
    { 
        QHBoxLayout *p = new QHBoxLayout( this );
        pLayoutTop = p;
    }
    else
    {
        QVBoxLayout *p = new QVBoxLayout( this );
        pLayoutTop = p;
    }
printf( "[PAH][%s][%s][%d] TODO: Create edit widget for QSizePolicy\n", __FILE__, __FUNCTION__, __LINE__ );
    // constraints
    {
        QGroupBox *     pGroupBox    = new QGroupBox( tr("Size Constraints"), this );
        QVBoxLayout *   pLayout      = new QVBoxLayout( pGroupBox );

        pSizeConstraintsWidget = new WSizeConstraintsWidgetInt( QSize(), QSize(), pGroupBox );
        pLayout->addWidget( pSizeConstraintsWidget );

        pLayoutTop->addWidget( pGroupBox );

        connect( pSizeConstraintsWidget, SIGNAL(signalChanged(const QSize &,const QSize &)), SIGNAL(signalChangedSizeConstraints(const QSize &,const QSize &)) );
    }
    // increment
    {
        QGroupBox *     pGroupBox    = new QGroupBox( tr("Size Increment"), this );
        QVBoxLayout *   pLayout      = new QVBoxLayout( pGroupBox );

        pSizeIncrementWidget = new WSizeIncrementWidgetInt( QSize(), pGroupBox );
        pLayout->addWidget( pSizeIncrementWidget );

        pLayoutTop->addWidget( pGroupBox );

        connect( pSizeIncrementWidget, SIGNAL(signalChanged(const QSize &)), SIGNAL(signalChangedSizeIncrement(const QSize &)) );
    }
    // margins
    {
        QGroupBox *     pGroupBox    = new QGroupBox( tr("Margins"), this );
        QVBoxLayout *   pLayout      = new QVBoxLayout( pGroupBox );

        pMarginsWidget = new WMarginsWidget( QMargins(), pGroupBox );
        pLayout->addWidget( pMarginsWidget );

        pLayoutTop->addWidget( pGroupBox );

        connect( pMarginsWidget, SIGNAL(signalChanged(const QMargins &)), SIGNAL(signalChangedMargins(const QMargins &)) );
    }
}

void WLayoutWidgetInt::setSizePolicy( const QSizePolicy &t )
{
    sizePolicy = t;
}

void WLayoutWidgetInt::setSizeConstraints( const QSize &sizeMinimum, const QSize &sizeMaximum )
{
    pSizeConstraintsWidget->setMinimum( sizeMinimum );
    pSizeConstraintsWidget->setMaximum( sizeMaximum );
}

void WLayoutWidgetInt::setSizeIncrement( const QSize &size )
{
    pSizeIncrementWidget->setValue( size );
}

void WLayoutWidgetInt::setMargins( const QMargins &m )
{
    pMarginsWidget->setValue( m );
}

QSizePolicy WLayoutWidgetInt::getSizePolicy()             { return sizePolicy;            }
QSize       WLayoutWidgetInt::getSizeConstraintMinimum()  { return pSizeConstraintsWidget->getMinimum();  }
QSize       WLayoutWidgetInt::getSizeConstraintMaximum()  { return pSizeConstraintsWidget->getMaximum();  }
QSize       WLayoutWidgetInt::getSizeIncrement()          { return pSizeIncrementWidget->getValue();      }
QMargins    WLayoutWidgetInt::getMargins()                { return pMarginsWidget->getValue();            }

void WLayoutWidgetInt::slotSizePolicy( const QSizePolicy &t )
{
    setSizePolicy( t );
}

void WLayoutWidgetInt::slotSizeConstraints( const QSize &sizeMinimum, const QSize &sizeMaximum )
{
    setSizeConstraints( sizeMinimum, sizeMaximum );
}

void WLayoutWidgetInt::slotSizeIncrement( const QSize &size )
{
    setSizeIncrement( size );
}

void WLayoutWidgetInt::slotMargins( const QMargins &m )
{
    setMargins( m );
}



