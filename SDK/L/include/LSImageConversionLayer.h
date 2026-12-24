/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Blue codebase.
 * [placeholder]
 *
 */
#ifndef H_LSImageConversionLayer
#define H_LSImageConversionLayer

#include "SSetting.h"

/*!
 * \brief Preferences/Context settings.
 * 
 * \author pharvey (4/21/23)
 */
class LSImageConversionLayer : public SSetting 
{
    Q_OBJECT
    Q_PROPERTY(Qt::ImageConversionFlag nColorMode READ getImageColorMode WRITE setImageColorMode NOTIFY signalChanged)
    Q_PROPERTY(Qt::ImageConversionFlag nAlphaDither READ getImageAlphaDither WRITE setImageAlphaDither NOTIFY signalChanged)
    Q_PROPERTY(Qt::ImageConversionFlag nDither READ getImageDither WRITE setImageDither NOTIFY signalChanged)
    Q_PROPERTY(Qt::ImageConversionFlag nDitherMode READ getImageDitherMode WRITE setImageDitherMode NOTIFY signalChanged)
public:
    LSImageConversionLayer();

    void setImageColorMode( Qt::ImageConversionFlag );
    void setImageAlphaDither( Qt::ImageConversionFlag );
    void setImageDither( Qt::ImageConversionFlag );
    void setImageDitherMode( Qt::ImageConversionFlag );
    void setSelected( Qt::ImageConversionFlag, Qt::ImageConversionFlag, Qt::ImageConversionFlag, Qt::ImageConversionFlag );

    Qt::ImageConversionFlag getImageColorMode()     { return nColorMode;    }
    Qt::ImageConversionFlag getImageAlphaDither()   { return nAlphaDither;  }
    Qt::ImageConversionFlag getImageDither()        { return nDither;       }
    Qt::ImageConversionFlag getImageDitherMode()    { return nDitherMode;   }

    virtual QWidget *getToolBar( QWidget *pParent ) override;
    virtual QWidget *getPanel( QWidget *pParent ) override;

    virtual void doDialog( QWidget *pParent ) override;
    virtual void doSave( QDomDocument *pdomDoc, QDomElement *pdomElem ) override;
    virtual void doLoad( QDomElement *pdomElem ) override;

protected:
    // ImageConversionFlags
    //      QPainter::drawImage()
    Qt::ImageConversionFlag nColorMode  = Qt::AutoColor;
    Qt::ImageConversionFlag nAlphaDither= Qt::ThresholdAlphaDither;
    Qt::ImageConversionFlag nDither     = Qt::DiffuseDither;
    Qt::ImageConversionFlag nDitherMode = Qt::AutoDither;
};

/*!
 * \brief Widget to edit LSImageConversionLayer.
 * 
 * \author pharvey (4/21/23)
 */
class LSImageConversionLayerWidget : public QWidget
{
    Q_OBJECT
public:
    LSImageConversionLayerWidget( QWidget *p, Qt::Orientation n );

public slots:
    void slotRefresh();

protected:
    LSImageConversionLayer *       pSetting;
    // nImageConversion
    QComboBox *     pColorMode;
    QComboBox *     pDither;
    QComboBox *     pAlphaDither;
    QComboBox *     pDitherMode;

protected slots:
    void slotImageColorMode( int );
    void slotImageAlphaDither( int );
    void slotImageDither( int );
    void slotImageDitherMode( int );
};

#endif


