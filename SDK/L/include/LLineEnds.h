/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Euphemia codebase.
 * [placeholder]
 *
 */

#ifndef H_LLineEnds
#define H_LLineEnds

#include "L.h"

class LLineEnds : public QObject
{
    Q_OBJECT
public:
    enum LineEndStyles
    {
        LineEndNone,
        LineEndArrow,
        LineEndBall
    };
    Q_ENUM(LLineEnds::LineEndStyles)

    LLineEnds();
    LLineEnds( const LLineEnds & );

    QPointF         pointBegin;
    QPointF         pointEnd;
    qreal           nBeginSize  = 5;
    qreal           nEndSize    = 5;
    LineEndStyles   nBeginStyle = LineEndNone;
    LineEndStyles   nEndStyle   = LineEndNone;

    virtual void doDrawLineEnd( QPainter *pPainter, LineEndStyles nStyle, const QLineF &line );

    bool operator==(const LLineEnds& other) const 
    {
        return  pointBegin  == other.pointBegin && 
                pointEnd    == other.pointEnd &&
                nBeginSize  == other.nBeginSize &&
                nEndSize    == other.nEndSize &&
                nBeginStyle == other.nBeginStyle &&
                nEndStyle   == other.nEndStyle;
    }

    LLineEnds& operator=(const LLineEnds& other) 
    {
        if (this == &other) return *this;
        pointBegin  = other.pointBegin;
        pointEnd    = other.pointEnd;
        nBeginSize  = other.nBeginSize;
        nEndSize    = other.nEndSize;
        nBeginStyle = other.nBeginStyle;
        nEndStyle   = other.nEndStyle;
        return *this;
    }

protected:
    virtual void doDrawLineEndArrow( QPainter *pPainter, const QLineF &line );
    virtual void doDrawLineEndBall( QPainter *pPainter, const QLineF &line );
};

#endif
