/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Blue codebase.
 * [placeholder]
 *
 */

#ifndef H_LSObject
#define H_LSObject

#include <SPen.h>
#include <SBrush.h>
#include <SText.h>
#include <STextContent.h>
#include <LSRender.h>

/*!
 * \brief Object settings.
 * 
 * Settings that are common (or mostly common) for all DRObjects and PATool tools.
 * 
 * DRObject inherits LObject which uses these settings.
 * PATool tools do not inherit LObject but use these settings as well. 
 * 
 * \author pharvey (2026-12-01)
 */
class LSObject : public SSetting 
{
    Q_OBJECT
public:
    LSObject();

    // we do not have our own properties just what we get from these settings
    SPen *          pPen;
    SBrush *        pBrush;
    SText *         pTextFormat;
    STextContent *  pTextContent;
    LSRender *      pRender;

    virtual QWidget *getToolBar( QWidget *pParent ) override;
    virtual QWidget *getPanel( QWidget *pParent ) override;
    virtual QWidget *getAdditionalPanels( QWidget *pParent ) override;

    virtual void doDialog( QWidget *pParent ) override;
    virtual void doSave( QDomDocument *pdomDoc, QDomElement *pdomElem ) override;   // noop
    virtual void doLoad( QDomElement *pdomElem ) override;                          // noop
};

/*!
 * \brief Widget for the tool bar.
 * 
 * We override slotMore so that we use our dialog. 
 * 
 * \author pharvey (2026-12-01)
 */
class LSObjectToolBar : public STextContentToolBar
{
    Q_OBJECT
public:
    LSObjectToolBar( QWidget *pParent );

protected slots:
    virtual void slotMore() override;
};

#endif


