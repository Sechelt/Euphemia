/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Euphemia codebase.
 * [placeholder]
 *
 */

#ifndef H_WGeometryWidget
#define H_WGeometryWidget

#include "W.h"

class WPosWidget;
class WPosWidgetInt;
class WSizeWidgetDouble;
class WSizeWidgetInt;

class WGeometryWidget : public QWidget
{
    Q_OBJECT
public:
    WGeometryWidget( const QPointF &, const QSizeF &, QWidget *pParent, bool bToolBar = false );

    void setPos( const QPointF &pointPos );
    void setSize( const QSizeF &size );

    QPointF getPos();
    QSizeF  getSize();

signals:
    void signalChangedPos( const QPointF &pointPos );
    void signalChangedSize( const QSizeF &size );

public slots:
    void slotPos( const QPointF &pointPos );
    void slotSize( const QSizeF &size );

protected:
    WPosWidget *  pPosWidget;
    WSizeWidgetDouble * pSizeWidget;
};

class WGeometryWidgetInt : public QWidget
{
    Q_OBJECT
public:
    WGeometryWidgetInt( const QRect &, QWidget *pParent, bool bToolBar = false );

    void setGeometry( const QRect &r );

    QRect getGeometry();

signals:
    void signalChangedGeometry( const QRect &r );

public slots:
    void slotGeometry( const QRect &r );

protected:
    WPosWidgetInt *     pPosWidget;
    WSizeWidgetInt *    pSizeWidget;

protected slots:
    virtual void slotChangedPos( const QPoint &pointPos );
    virtual void slotChangedSize( const QSize &size );
};

#endif 

