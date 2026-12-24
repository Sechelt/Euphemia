/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Blue codebase.
 * [placeholder]
 *
 */

#ifndef H_PASpray
#define H_PASpray

#include <SSetting.h>

#include "PAToolFree.h"

class PASpray : public PAToolFree
{
    Q_OBJECT
public:
    PASpray( PAPaint *pLayer );

    virtual QRectF getRect() { return r; }

    virtual void doPress( PMouseEvent *pEvent ) override;
    virtual void doMove( PMouseEvent *pEvent ) override;
    virtual void doRelease( PMouseEvent *pEvent ) override;

protected:
    SSetting *      pSettingSpray;
    int             nRadius = 10;
    int             nPoints = 5;

    Qt::MouseButton button  = Qt::NoButton;
    QRectF           r;      /*!< cursor rect                                                            */

    void doPaint( QPainter *pPainter, bool bCommit = true );

    void doSpray( const QPointF & );

    void doDrawState( const QPointF & );
    void doIdleState();

protected slots:
    void slotRefreshSpray();

private:
    double getRandom();
};

#endif
