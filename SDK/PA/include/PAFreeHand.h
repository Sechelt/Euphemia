/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Blue codebase.
 * [placeholder]
 *
 */

#ifndef H_PAFreeHand
#define H_PAFreeHand

#include <PASFreeHand.h>

#include "PAToolFree.h"

class PAFreeHand : public PAToolFree
{
    Q_OBJECT
public:
    PAFreeHand( PAPaint *pLayer );

    virtual QRectF getRect() { return r; }

    void doPress( PMouseEvent *pEvent ) override;
    void doMove( PMouseEvent *pEvent ) override;
    void doRelease( PMouseEvent *pEvent ) override;

protected:
    SSetting *          pSettingFreeHand;
    PASFreeHand::Shapes nShape;
    QSize               size;
    QImage              image;
    bool                bLineTo;

    Qt::MouseButton button  = Qt::NoButton;
    QPointF          pointLast;
    QRectF           r;              /*!< cursor rect                                                            */
    QImage          imagePen;

    QImage  getPenImage();
    QSize   getPenSize();

    void doPaint( QPainter *pPainter, bool bCommit = true );

    void doDraw( QPainter *pPainter, const QRectF & );
    void doDrawPen( QPainter *pPainter, const QRectF & );
    void doDrawEllipse( QPainter *pPainter, const QRectF & );
    void doDrawRectangle( QPainter *pPainter, const QRectF & );
    void doDrawCross( QPainter *pPainter, const QRectF & );
    void doDrawImage( QPainter *pPainter, const QRectF & );

    void doDrawState( const QPointF & );
    void doIdleState();

protected slots:
    void slotRefreshPen();
    void slotRefreshBrush();
    void slotRefreshFreeHand();
};

#endif
