/*
 * Copyright 2020-2026, Peter Harvey <pharvey@codebydesign.com>
 * All rights reserved.
 *
 * This file is part of the Blue codebase.
 * [placeholder]
 *
 */

#ifndef H_PARectangle
#define H_PARectangle

#include <SSetting.h>

#include "PATool.h"

class PARectangle : public PATool
{
    Q_OBJECT
public:
    PARectangle( PAPaint *pLayer );
    virtual ~PARectangle();

    virtual QRectF  getRect() override { return r.normalized(); }
    virtual QImage  getCopy() override;

    virtual void doDoubleClick( PMouseEvent *pEvent ) override;
    virtual void doPress( PMouseEvent *pEvent ) override;
    virtual void doMove( PMouseEvent *pEvent ) override; 
    virtual void doRelease( PMouseEvent *pEvent ) override;
    virtual void doCommit() override;

protected:
    SSetting *      pSettingRectangle;
    bool            bBind       = false;
    Qt::SizeMode    nSizeMode   = Qt::RelativeSize;
    qreal           nXRadius    = 0;
    qreal           nYRadius    = 0;

    QRectF r;

    virtual void doPaint( QPainter *, bool bCommit = true );
    virtual bool doPaintText( QPainter * );
    virtual void doDrawState( const QPointF & ) override;
    virtual void doManipulateState() override;
    virtual void doIdleState() override;
    virtual void doCreateHandles() override;
    virtual void doSyncHandles() override;
    virtual void doMoveHandle( const QPointF &pointPos );
    virtual void doSyncHandleTypes();

protected slots:
    virtual void slotRefreshRectangle();
};

#endif
