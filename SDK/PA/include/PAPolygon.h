/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Blue codebase.
 * [placeholder]
 *
 */

#ifndef H_PAPolygon
#define H_PAPolygon

#include "PAPolyline.h"

class PAPolygon : public PAPolyline
{
    Q_OBJECT
public:
    PAPolygon( PAPaint *pLayer );

protected:
    virtual void doPaint( QPainter *, bool bCommit = true ) override;
};

class PAPolygonFilled : public PAPolygon
{
    Q_OBJECT
public:
    SSetting *pSettingPolygon;
    Qt::FillRule nFillRule = Qt::OddEvenFill;

    PAPolygonFilled( PAPaint *pLayer );

protected:
    virtual void doPaint( QPainter *, bool bCommit = true ) override;

protected slots:
    void slotRefreshPolygon();
};


#endif
