/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Euphemia codebase.
 * [placeholder]
 *
 */

#ifndef H_WTextAlignWidget
#define H_WTextAlignWidget

#include "W.h"
#include "WTextHAlignComboBox.h"
#include "WTextVAlignComboBox.h"

class WTextAlignWidget : public QWidget
{
    Q_OBJECT
public:
    WTextAlignWidget( Qt::Alignment nAlignment, QWidget *pParent, Qt::Orientation nOrientation = Qt::Vertical, bool bComboText = false );

    void setAlignment( Qt::Alignment );
    Qt::Alignment getAlignment();

signals:
    void signalChanged( Qt::Alignment );

protected:
    WTextHAlignComboBox *pHAlign;
    WTextVAlignComboBox *pVAlign;

protected slots:
    void slotHAlign( Qt::AlignmentFlag );
    void slotVAlign( Qt::AlignmentFlag );
};

#endif 

