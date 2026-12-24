/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Blue codebase.
 * [placeholder]
 *
 */
#ifndef H_LSText
#define H_LSText

#include <WColorButton.h>
#include <WTextHAlignComboBox.h>
#include <WTextVAlignComboBox.h>

#include "SText.h"
#include "STextContent.h"

/*!
 * \brief DRText settings.
 * 
 * This provides settings for PAText and DRText.
 * We do not display a rect so we want to ignore pen and brush in our settings.
 * 
 * \author pharvey (2026-11-23)
 */
class LSText : public SSetting 
{
    Q_OBJECT
public:
    LSText();

    SText *         pText;
    STextContent *  pTextContent;

    // no need for LSRectangle, or even LSObject stuff here
    // we just use SText and STextContent
    virtual QWidget *   getButton( QWidget *pParent ) override;
    virtual QWidget *   getToolBar( QWidget *pParent ) override;
    virtual QWidget *   getPanel( QWidget *pParent ) override;
    virtual QWidget *   getAdditionalPanels( QWidget *pParent ) override;

    virtual void doDialog( QWidget *pParent ) override;
    virtual void doSave( QDomDocument *pdomDoc, QDomElement *pdomElem ) override;
    virtual void doLoad( QDomElement *pdomElem ) override;                       
};

/*!
 * \brief Tool bar widget for LSText.
 * 
 * We have this because we need to invoke a dialog for LSText not STextContent.
 * 
 * \author pharvey (2026-11-27)
 */
class LSTextToolBar : public STextContentToolBar
{
    Q_OBJECT
public:
    LSTextToolBar( QWidget *pParent );

protected slots:
    virtual void slotMore() override;
};


#endif


