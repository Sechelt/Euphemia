/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Euphemia codebase.
 * [placeholder]
 *
 */

#include "LibInfo.h"
#include "WLabelButton.h"

WLabelButton::WLabelButton( QWidget *pParent )
    : QLabel( pParent )
{
}

void WLabelButton::mouseReleaseEvent( QMouseEvent *pEvent )
{
    QLabel::mouseReleaseEvent( pEvent );
    emit signalClicked();
}

