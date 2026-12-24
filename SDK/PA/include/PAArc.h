/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Blue codebase.
 * [placeholder]
 *
 */

#ifndef H_PAArc
#define H_PAArc

#include "PARectangle.h"

/*!
 * \brief Draw and Arc. 
 *  
 * This acts like PAEllipse. It is sized and moved by sizing and moving a virtual rectangle. 
 *  
 * This has two additional handles; Start and End angle.
 * The arc drawn is the part of the ellipse that exists between Start and End angles. 
 *  
 * The arc is always drawn clockwise. That is to say; the span is always positive. 
 * 
 * \author pharvey (2/28/23)
 */
class PAArc : public PARectangle
{
    Q_OBJECT
public:
    PAArc( PAPaint *pLayer );

    virtual void doMove( PMouseEvent *pEvent ) override; 
    virtual void doRelease( PMouseEvent *pEvent ) override;

protected:
    // keeping track of points here simplifies some operations
    QPointF pointStart;      /*!< last handle pos for nStartAngle                                            */
    QPointF pointStop;       /*!< last handle pos for nSpan                                                  */
    int nStartAngle;        /*!< start angle in degrees. 0 = east                                           */
    int nEndAngle;          /*!< end angle in degrees. 180 = west                                           */

    virtual void doPaint( QPainter *, bool bCommit = true );
    virtual void doDrawState( const QPointF & ) override;
    virtual void doCreateHandles() override;
    virtual void doSyncHandles() override;
    virtual void doMoveHandle( const QPointF &pointPos );
};


#endif
