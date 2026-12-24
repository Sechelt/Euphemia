/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Euphemia codebase.
 * [placeholder]
 *
 */

#ifndef H_WPosWidget
#define H_WPosWidget

#include "W.h"

/*!
 * \brief Manage position.
 * 
 * \author pharvey (7/25/20)
 */
class WPosWidget : public QWidget
{
    Q_OBJECT
public:
    WPosWidget( const QPointF &pointPos, QWidget *pParent, bool bToolBar = false );

    void setValue( const QPointF &pointPos );

    QPointF getValue();

signals:
    void signalChanged( const QPointF &pointPos );

public slots:
    void slotValue( const QPointF &pointPos );

protected:
    QDoubleSpinBox *pSpinBoxX;
    QDoubleSpinBox *pSpinBoxY;

protected slots:
    void slotChanged();
};

class WPosWidgetInt : public QWidget
{
    Q_OBJECT
public:
    WPosWidgetInt( const QPoint &pointPos, QWidget *pParent, bool bToolBar = false );

    void setValue( const QPoint &pointPos );

    QPoint getValue();

signals:
    void signalChanged( const QPoint &pointPos );

public slots:
    void slotValue( const QPoint &pointPos );

protected:
    QSpinBox *pSpinBoxX;
    QSpinBox *pSpinBoxY;

protected slots:
    void slotChanged();
};

#endif 

