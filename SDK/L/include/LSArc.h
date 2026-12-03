/*
 * Copyright 2020-2026, Peter Harvey <pharvey@codebydesign.com>
 * All rights reserved.
 *
 * This file is part of the Blue codebase.
 * [placeholder]
 *
 */

#ifndef H_LSArc
#define H_LSArc

#include <SPen.h>
#include <SText.h>
#include <STextContent.h>
#include <LSRender.h>

class LSArc : public SSetting 
{
    Q_OBJECT
public:
    LSArc();

    // we do not have our own properties just what we get from these settings
    SPen *          pPen;
    SText *         pTextFormat;
    STextContent *  pTextContent;
    LSRender *      pRender;

    virtual QWidget *   getToolBar( QWidget *pParent ) override;
    virtual QWidget *   getPanel( QWidget *pParent ) override;
    virtual QWidget *   getAdditionalPanels( QWidget *pParent ) override;

    virtual void doDialog( QWidget *pParent ) override;
    virtual void doSave( QDomDocument *pdomDoc, QDomElement *pdomElem ) override;   // noop
    virtual void doLoad( QDomElement *pdomElem ) override;                          // noop
};

/*!
 * \brief Widget for the tool bar.
 * 
 * We override slotMore so that we use our dialog. 
 * 
 * \author pharvey (2026-12-03)
 */
class LSArcToolBar : public STextContentToolBar
{
    Q_OBJECT
public:
    LSArcToolBar( QWidget *pParent );

protected slots:
    virtual void slotMore() override;
};

#endif


