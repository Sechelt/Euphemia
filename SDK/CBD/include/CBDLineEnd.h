/*
 * Copyright 2020-2026, Peter Harvey <pharvey@codebydesign.com>
 * All rights reserved.
 *
 * This file is part of the Euphemia codebase.
 * [placeholder]
 *
 */

#ifndef H_CBDLineEnd
#define H_CBDLineEnd

#include "CBD.h"

class CBDLineEnd 
{
public:
    enum LineEndStyles
    {
        LineEndNone,
        LineEndArrow,
        LineEndBall
    };

    QPointF         pointBegin;
    QPointF         pointEnd;
    qreal           nBeginSize  = 5;
    qreal           nEndSize    = 5;
    LineEndStyles   nBeginStyle = LineEndNone;
    LineEndStyles   nEndStyle   = LineEndNone;

    virtual void doDrawLineEnd( QPainter *pPainter, LineEndStyles nStyle, const QLineF &line );

protected:
    virtual void doDrawLineEndArrow( QPainter *pPainter, const QLineF &line );
    virtual void doDrawLineEndBall( QPainter *pPainter, const QLineF &line );
};

#endif
