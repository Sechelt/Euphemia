/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Blue codebase.
 * [placeholder]
 *
 */

#ifndef H_PAPolyline
#define H_PAPolyline

#include <LSLine.h>

#include "PATool.h"

class PAPolyline : public PATool
{
    Q_OBJECT
public:
    PAPolyline( PAPaint *pLayer );
    virtual ~PAPolyline();

    virtual QRectF getRect() override { return polygon.boundingRect(); }
    virtual QImage getCopy() override;

    virtual void doDoubleClick( PMouseEvent * ) override;
    virtual void doPress( PMouseEvent * ) override;
    virtual void doMove( PMouseEvent * ) override; 
    virtual void doRelease( PMouseEvent * ) override;
    virtual void doCommit() override;

protected:
    // settings
    LSLine *    pSettingLine;
    LLineEnds   lineEnds;

    QPolygonF   polygon;
    QPointF     pointMouse;     /*!< when moving in draw state we have a temp line following the mouse from the last polygon point */

    virtual void doPaint( QPainter *, bool bCommit = true );
    virtual void doPaintLineEnds( QPainter *pPainter );
    virtual void doDrawState( const QPointF & ) override;
    virtual void doManipulateState() override;
    virtual void doIdleState() override;
    virtual void doCreateHandles() override;
    virtual void doSyncHandles() override;
    virtual void doMoveHandle( const QPointF &pointPos );
    virtual void doRemovePoint();

    virtual bool shouldRemovePoint();

protected slots:
    virtual void slotRefreshLine();

private:
    void doDump();
};

#endif
