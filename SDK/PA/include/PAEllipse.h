/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Blue codebase.
 * [placeholder]
 *
 */

#ifndef H_PAEllipse
#define H_PAEllipse

#include "PARectangle.h"

class PAEllipse : public PARectangle
{
    Q_OBJECT
public:
    PAEllipse( PAPaint *pLayer );

protected:
    virtual void doPaint( QPainter *, bool bCommit = true );
};

class PAEllipseFilled : public PAEllipse
{
    Q_OBJECT
public:
    PAEllipseFilled( PAPaint *pLayer );

protected:
    void doPaint( QPainter *, bool bCommit = true ) override;
};


#endif
