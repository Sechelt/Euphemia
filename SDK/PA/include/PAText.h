/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Blue codebase.
 * [placeholder]
 *
 */

#ifndef H_PAText
#define H_PAText

#include <SText.h>

#include "PARectangle.h"

class PAText : public PARectangle
{
    Q_OBJECT
public:
    PAText( PAPaint *pLayer );

    virtual void doRelease( PMouseEvent *pEvent ) override;
    virtual void doCommit() override;

protected:
    virtual void doPaint( QPainter *, bool bCommit = true );

protected slots:
    virtual void slotRefreshRectangle() override; // so we can make this a noop
};

#endif
