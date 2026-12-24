/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Blue codebase.
 * [placeholder]
 *
 */

#ifndef H_PALine
#define H_PALine

// #include <SSetting.h>
#include <LSLine.h>

#include "PATool.h"

class PALine : public PATool
{
    Q_OBJECT
public:

    PALine( PAPaint *pLayer );
    virtual ~PALine();

    virtual QRectF getRect() override { return QRectF( lineEnds.pointBegin, lineEnds.pointEnd ).normalized(); }
    virtual QImage getCopy() override;

    virtual void doDoubleClick( PMouseEvent *pEvent ) override;
    virtual void doPress( PMouseEvent *pEvent ) override;
    virtual void doMove( PMouseEvent *pEvent ) override; 
    virtual void doRelease( PMouseEvent *pEvent ) override;
    virtual void doCommit() override;

protected:
    SSetting *  pSettingLine;
    LLineEnds  lineEnds;

    virtual void doPaint( QPainter *, bool bCommit = true );

    virtual void doDrawLineEnds( QPainter *pPainter );

    virtual void doDrawState( const QPointF & ) override;
    virtual void doManipulateState() override;
    virtual void doIdleState() override;

    virtual void doCreateHandles() override;
    virtual void doSyncHandles() override;
    virtual void doMoveHandle( const QPointF &pointPos );

protected slots:
    virtual void slotRefreshLine();
};

#endif
