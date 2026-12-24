/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Euphemia codebase.
 * [placeholder]
 *
 */

#ifndef H_WLayoutWidget
#define H_WLayoutWidget

#include "W.h"

class WSizeHintWidget;
class WMarginsWidget;
class WStretchWidget;
class WSizeConstraintsWidget;
class WSizeConstraintsWidgetInt;
class WSizeIncrementWidgetInt;

class WLayoutWidget : public QWidget
{
    Q_OBJECT
public:
    WLayoutWidget( QWidget *pParent, bool bToolBar = false );

    void setSizeHint( const QSizeF &size );
    void setMargins( const QMargins &m );
    void setSizeConstraints( const QSizeF &sizeMinimum, const QSizeF &sizeMaximum );
    void setStretch( const QSizeF &sizeStretch );

    QSizeF      getSizeHint();
    QMargins    getMargins();
    QSizeF      getSizeConstraintMinimum();
    QSizeF      getSizeConstraintMaximum();
    QSizeF      getStretch();

signals:
    void signalChangedSizeHint( const QSizeF &size );
    void signalChangedMargins( const QMargins &m );
    void signalChangedSizeConstraints( const QSizeF &sizeMinimum, const QSizeF &sizeMaximum );
    void signalChangedStretch( const QSizeF &sizeStretch );

public slots:
    void slotSizeHint( const QSizeF &size );
    void slotMargins( const QMargins &m );
    void slotSizeConstraints( const QSizeF &sizeMinimum, const QSizeF &sizeMaximum );
    void slotStretch( const QSizeF &size );

protected:
    WSizeHintWidget *       pSizeHintWidget;
    WMarginsWidget *        pMarginsWidget;
    WSizeConstraintsWidget *pSizeConstraintsWidget;
    WStretchWidget *        pStretchWidget;
};

class WLayoutWidgetInt : public QWidget
{
    Q_OBJECT
public:
    WLayoutWidgetInt( QWidget *pParent, bool bToolBar = false );

    void setSizePolicy( const QSizePolicy & );
    void setSizeConstraints( const QSize &sizeMinimum, const QSize &sizeMaximum );
    void setSizeIncrement( const QSize &size );
    void setMargins( const QMargins &m );

    QSizePolicy getSizePolicy();
    QSize       getSizeConstraintMinimum();
    QSize       getSizeConstraintMaximum();
    QSize       getSizeIncrement();
    QMargins    getMargins();

signals:
    void signalChangedSizePolicy( const QSizePolicy & );
    void signalChangedSizeConstraints( const QSize &sizeMinimum, const QSize &sizeMaximum );
    void signalChangedSizeIncrement( const QSize &size );
    void signalChangedMargins( const QMargins &m );

public slots:
    void slotSizePolicy( const QSizePolicy & );
    void slotSizeConstraints( const QSize &sizeMinimum, const QSize &sizeMaximum );
    void slotSizeIncrement( const QSize &size );
    void slotMargins( const QMargins &m );

protected:
    // no editor for QSizePolicy at the moment
    QSizePolicy sizePolicy;
    //
    WSizeConstraintsWidgetInt * pSizeConstraintsWidget;
    WSizeIncrementWidgetInt *   pSizeIncrementWidget;
    WMarginsWidget *            pMarginsWidget;
};

#endif 

