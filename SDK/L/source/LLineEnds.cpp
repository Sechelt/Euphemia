/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Euphemia codebase.
 * [placeholder]
 *
 */

#include "LLineEnds.h"

LLineEnds::LLineEnds()
    : QObject()
{
}

LLineEnds::LLineEnds( const LLineEnds &t )
    : QObject()
{
    *this = t;
}  

void LLineEnds::doDrawLineEnd( QPainter *pPainter, LLineEnds::LineEndStyles nStyle, const QLineF &line )
{
    switch ( nStyle )
    {
        case LLineEnds::LineEndArrow:
            doDrawLineEndArrow( pPainter, line );
            break;
        case LLineEnds::LineEndBall:
            doDrawLineEndBall( pPainter, line );
            break;
        case LLineEnds::LineEndNone:
            break;
    };
}

void LLineEnds::doDrawLineEndArrow( QPainter *pPainter, const QLineF &line )
{
    // draw at p1
    const qreal Pi = 3.14;
    double angle = ::acos( line.dx() / line.length() );

    qreal nSize = 6;
    if ( line.p1() == pointBegin )
        nSize = nBeginSize;
    else
        nSize = nEndSize;

    if ( line.dy() >= 0 )
        angle = (Pi * 2) - angle;

    QPointF arrowP1 = line.p1() + QPointF( sin( angle + Pi / 3 ) * nSize,
                                           cos( angle + Pi / 3 ) * nSize );
    QPointF arrowP2 = line.p1() + QPointF( sin( angle + Pi - Pi / 3 ) * nSize,
                                           cos( angle + Pi - Pi / 3 ) * nSize );

    QPolygonF polygonArrow;
    polygonArrow << line.p1() << arrowP1 << arrowP2;
    pPainter->drawPolygon( polygonArrow );
}

void LLineEnds::doDrawLineEndBall( QPainter *pPainter, const QLineF &line )
{
    // draw at p1
    qreal nSize = 6;
    if ( line.p1() == pointBegin )
        nSize = nBeginSize;
    else
        nSize = nEndSize;

    pPainter->drawEllipse( line.p1(), nSize, nSize );
}


