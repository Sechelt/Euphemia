/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Euphemia codebase.
 * [placeholder]
 *
 */

#include "LibInfo.h"
#include "WTextAlignWidget.h"

WTextAlignWidget::WTextAlignWidget( Qt::Alignment nAlignment, QWidget *pParent, Qt::Orientation nOrientation, bool bComboText )
    : QWidget( pParent )
{
    Qt::AlignmentFlag nHAlign = static_cast<Qt::AlignmentFlag>(static_cast<int>(nAlignment & Qt::AlignHorizontal_Mask));
    Qt::AlignmentFlag nVAlign = static_cast<Qt::AlignmentFlag>(static_cast<int>(nAlignment & Qt::AlignVertical_Mask));

    if (  nOrientation == Qt::Vertical )
    {
        QFormLayout *pLayout  = new QFormLayout( this );
        pHAlign = new WTextHAlignComboBox( nHAlign, this, bComboText );
        pVAlign = new WTextVAlignComboBox( nVAlign, this, bComboText );

        pLayout->addRow( tr("Horizontal"), pHAlign );
        pLayout->addRow( tr("Vertical"), pVAlign );
    }
    else
    {
        QHBoxLayout *pLayout  = new QHBoxLayout( this );
        pHAlign = new WTextHAlignComboBox( nHAlign, this, bComboText );
        pVAlign = new WTextVAlignComboBox( nVAlign, this, bComboText );

        pLayout->addWidget( pHAlign );
        pLayout->addWidget( pVAlign );
    }

    connect( pHAlign, SIGNAL(signalChanged(Qt::AlignmentFlag)), SLOT(slotHAlign(Qt::AlignmentFlag)) );
    connect( pVAlign, SIGNAL(signalChanged(Qt::AlignmentFlag)), SLOT(slotVAlign(Qt::AlignmentFlag)) );
}

void WTextAlignWidget::setAlignment( Qt::Alignment nAlignment )
{
    Qt::AlignmentFlag nHAlign = static_cast<Qt::AlignmentFlag>(static_cast<int>(nAlignment & Qt::AlignHorizontal_Mask));
    Qt::AlignmentFlag nVAlign = static_cast<Qt::AlignmentFlag>(static_cast<int>(nAlignment & Qt::AlignVertical_Mask));
    pHAlign->setValue( nHAlign );
    pVAlign->setValue( nVAlign );
}

Qt::Alignment WTextAlignWidget::getAlignment()
{
    return ( pHAlign->getValue() | pVAlign->getValue() );
}

void WTextAlignWidget::slotHAlign( Qt::AlignmentFlag )
{
    emit signalChanged( pHAlign->getValue() | pVAlign->getValue() );
}
 
void WTextAlignWidget::slotVAlign( Qt::AlignmentFlag )
{
    emit signalChanged( pHAlign->getValue() | pVAlign->getValue() );
}
 
