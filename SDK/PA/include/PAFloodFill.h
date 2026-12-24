/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Blue codebase.
 * [placeholder]
 *
 */

#ifndef H_PAFloodFill
#define H_PAFloodFill

#include "PAToolFree.h"

class PAFloodFill : public PAToolFree
{
    Q_OBJECT
public:
    PAFloodFill( PAPaint *pLayer );

    virtual QRectF getRect() { return r; }

    void doPress( PMouseEvent *pEvent ) override;
    void doMove( PMouseEvent *pEvent ) override;
    void doRelease( PMouseEvent *pEvent ) override;

protected:
    QRectF       r;                  /*!< cursor rect                                                            */
    QImage *    pImage = nullptr;

    void doPaint( QPainter *pPainter, bool bCommit = true ) override;

    void doDrawState( const QPointF & ) override {}
    void doIdleState() override {} 

private:
    void doFillFlood( const QPointF &pointSeed );    
    void doFillFloodColor( const QPointF &pointSeed );    
    void doFillFloodTiled( const QPointF &pointSeed );
    void doFillGradient( const QPointF &pointSeed );    
};

#endif
