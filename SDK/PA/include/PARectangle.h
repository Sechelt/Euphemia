/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Blue codebase.
 * [placeholder]
 *
 */

#ifndef H_PARectangle
#define H_PARectangle

#include <SSetting.h>

#include "PATool.h"

/*!
 * \brief A rectangle with no fill.
 * 
 * This will never fill.
 * It ignores the brush.
 * 
 * \author pharvey (2026-12-05)
 */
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

/*!
 * \brief A rectangle with fill.
 * 
 * This will always fill.
 * It will force solid brush style if brush style is none.
 * 
 * \author pharvey (2026-12-05)
 */
class PARectangleFilled : public PARectangle
{
    Q_OBJECT
public:
    PARectangleFilled( PAPaint *pLayer );

protected:
    virtual void doPaint( QPainter *, bool bCommit = true ) override;
};

#endif
