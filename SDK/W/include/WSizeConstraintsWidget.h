/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Euphemia codebase.
 * [placeholder]
 *
 */

#ifndef H_WSizeConstraintsWidget
#define H_WSizeConstraintsWidget

#include "W.h"

/*!
 * \brief Manage mininum and maximum size.
 *  
 * Here we manage the; 
 *  
 * - minimum and maximum Width
 * - minimum and maximum Height
 *  
 * The values entered are *requested* via a signal sent to the object.
 * The actual values (if changed) come in via signal from the object. 
 *  
 * The interface is; 
 *  
 * - a pair of spin boxs for Width 
 * - a pair of spin boxs for Height 
 *  
 * \param  sizeMinumum - min Width,Height 
 * \param  sizeMaximum - max Width,Height
 *  
 * \author pharvey (7/25/20)
 */
class WSizeConstraintsWidget : public QWidget
{
    Q_OBJECT
public:
    WSizeConstraintsWidget( const QSizeF &sizeMinimum, const QSizeF &sizeMaximum, QWidget *pParent, bool bToolBar = false );

    void setValue( const QSizeF &sizeMinimum, const QSizeF &sizeMaximum );
    void setMinimum( const QSizeF &size );
    void setMaximum( const QSizeF &size );

    QSizeF getMinimum() { return QSize( pSpinBoxMinWidth->value(), pSpinBoxMinHeight->value() ); }
    QSizeF getMaximum() { return QSize( pSpinBoxMaxWidth->value(), pSpinBoxMaxHeight->value() ); }

signals:
    void signalChanged( const QSizeF &sizeMinimum, const QSizeF &sizeMaximum );

public slots:
    void slotValue( const QSizeF &sizeMinimum, const QSizeF &sizeMaximum );

protected:
    QDoubleSpinBox *pSpinBoxMinWidth;
    QDoubleSpinBox *pSpinBoxMinHeight;

    QDoubleSpinBox *pSpinBoxMaxWidth;
    QDoubleSpinBox *pSpinBoxMaxHeight;

protected slots:
    void slotChanged();
};

class WSizeConstraintsWidgetInt : public QWidget
{
    Q_OBJECT
public:
    WSizeConstraintsWidgetInt( const QSize &sizeMinimum, const QSize &sizeMaximum, QWidget *pParent, bool bToolBar = false );

    void setValue( const QSize &sizeMinimum, const QSize &sizeMaximum );
    void setMinimum( const QSize &size );
    void setMaximum( const QSize &size );

    QSize getMinimum() { return QSize( pSpinBoxMinWidth->value(), pSpinBoxMinHeight->value() ); }
    QSize getMaximum() { return QSize( pSpinBoxMaxWidth->value(), pSpinBoxMaxHeight->value() ); }

signals:
    void signalChanged( const QSize &sizeMinimum, const QSize &sizeMaximum );

public slots:
    void slotValue( const QSize &sizeMinimum, const QSize &sizeMaximum );

protected:
    QSpinBox *pSpinBoxMinWidth;
    QSpinBox *pSpinBoxMinHeight;

    QSpinBox *pSpinBoxMaxWidth;
    QSpinBox *pSpinBoxMaxHeight;

protected slots:
    void slotChanged();
};

#endif 

