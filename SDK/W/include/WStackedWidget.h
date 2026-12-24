/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Euphemia codebase.
 * [placeholder]
 *
 */

#ifndef H_WStackedWidget
#define H_WStackedWidget

#include "W.h"

/*!
 * \class WStackedWidget 
 * \brief A stacked widget with a combobox for selecting which widget to show. 
 * 
 * This may be used for; \sa AWPropWidget and \sa DStencilsWidget.
 * 
 * \author pharvey (2/6/20)
 */
class WStackedWidget : public QWidget
{
    Q_OBJECT
public:
    WStackedWidget( QWidget *pParent );

    void setName( int nIndex, const QString &stringName );
    void addWidget( const QString &stringName, QWidget *pWidget );
    void insertWidget( int nIndex, const QString &stringName, QWidget *pWidget );
    void removeWidget( const QString &stringName );
    void removeWidget( QWidget *pWidget );
    void removeWidget( int nIndex );
    void setCurrent( const QString &stringName );
    void setCurrent( QWidget *pWidget );
    int count();
    QWidget *widget( int nIndex );

    void doClear();

signals:
    void signalCurrentChanged( QWidget *pWidget );
    void signalCurrentChanged( const QString &stringName );

protected:
    QComboBox *     pComboBox;
    QStackedWidget *pStackedWidget;

    QVector<QWidget*> vectorWidgets; // needed because pStackedWidget has a widget which contains these

protected slots:
    void slotIndex( int nIndex );
};

#endif 

