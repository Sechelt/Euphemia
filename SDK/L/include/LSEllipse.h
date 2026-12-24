/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Blue codebase.
 * [placeholder]
 *
 */
#ifndef H_LSEllipse
#define H_LSEllipse

#include "SSetting.h"

/*!
 * \brief Preferences/Context settings for LSEllipse.
 * 
 * \author pharvey (3/15/23)
 */
class LSEllipse : public SSetting 
{
    Q_OBJECT
    Q_PROPERTY(bool bBind READ getBind WRITE setBind NOTIFY signalChanged)
public:
    LSEllipse();

    void setBind( bool );
    void setSelected( bool );

    bool             getBind()       { return bBind;     }
    virtual QWidget *getToolBar( QWidget *pParent ) override;
    virtual QWidget *getPanel( QWidget *pParent ) override;
    virtual QWidget *getAdditionalPanels( QWidget *pParent ) override;

    virtual void doDialog( QWidget *pParent ) override;
    virtual void doSave( QDomDocument *pdomDoc, QDomElement *pdomElem ) override;
    virtual void doLoad( QDomElement *pdomElem ) override;

protected:
    bool bBind = false;            /*!< true = make squares/circles                                */
};

/*!
 * \brief   Edit widget for use in a tool bar. 
 *          Edits LSEllipse.
 *  
 * Horizontal layout.
 * 
 * \author pharvey (3/14/23)
 */
class LSEllipseToolBar : public QWidget
{
    Q_OBJECT
public:
    LSEllipseToolBar( QWidget *p );

public slots:
    void slotRefresh();

protected slots:
    void slotBind( Qt::CheckState );
    virtual void slotMore();

protected:
    LSEllipse *     pSetting;
    QCheckBox *     pBind;
    QToolButton *   pMore;
};

/*!
 * \brief   Edit widget for use in a dialog or a dock.
 *          Edits LSEllipse.
 *  
 * Form (Vertical) layout with labels.
 * 
 * \author pharvey (3/14/23)
 */
class LSEllipsePanel : public QWidget
{
    Q_OBJECT
public:
    LSEllipsePanel( QWidget *p );

public slots:
    void slotRefresh();

protected slots:
    void slotBind( Qt::CheckState );

protected:
    LSEllipse *pSetting;

    QCheckBox *pBind;
};

/*!
 * \brief Preferences/Context settings for LSEllipse which does not allow fill. 
 * 
 * \author pharvey (2026-12-05)
 */
class LSEllipseNoFill : public LSEllipse 
{
    Q_OBJECT
public:
    LSEllipseNoFill();

    virtual QWidget *getToolBar( QWidget *pParent ) override;
    virtual QWidget *getAdditionalPanels( QWidget *pParent ) override;

    virtual void doDialog( QWidget *pParent ) override;
};

/*!
 * \brief Tool bar widget.
 * 
 * We need to use LSEllipseNoFill not LSEllipse.
 * 
 * \author pharvey (2026-12-05)
 */
class LSEllipseNoFillToolBar : public LSEllipseToolBar
{
    Q_OBJECT
public:
    LSEllipseNoFillToolBar( QWidget *p );
};

#endif


