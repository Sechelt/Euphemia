/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Blue codebase.
 * [placeholder]
 *
 */

#ifndef H_WColorsPickerDialog
#define H_WColorsPickerDialog

#include "W.h"

#ifndef CBD_OLDCOLORPICKER
#include <WColorPickerObject.h>
#endif

class WColorsPickerWidget;

class WColorsPickerDialog : public QDialog
{
    Q_OBJECT
public:
    WColorsPickerDialog( const QColor &color, QWidget *pParent = nullptr, bool bShowPaletteColor = false );
    ~WColorsPickerDialog();

    QColor getColor();
    static QColor getColor( bool *pOk, const QColor &color, QWidget *pParent, bool bShowPaletteColor = false );

public slots:
    void slotColorPicker();                     /*!< enter 'color picker' mode                                  */

#ifndef CBD_OLDCOLORPICKER
protected slots:
    void slotColorPicked( const QColor & );
#endif

protected:
#ifdef CBD_OLDCOLORPICKER
    bool                    bColorPicker    = false;           /*!< true if we are in 'color picker' mode                      */
#else
    WColorPickerObject      colorPickerObject;
#endif
    bool                    bShowPaletteColor;
    WColorsPickerWidget *   pColorPickerWidget;

    void mousePressEvent( QMouseEvent *pEvent ) override;

    void doLoadState();
    void doSaveState();
};

#endif 

