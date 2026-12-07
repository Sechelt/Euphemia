/*
 * Copyright 2020-2026, Peter Harvey <pharvey@codebydesign.com>
 * All rights reserved.
 *
 * This file is part of the Blue codebase.
 * [placeholder]
 *
 */

#ifndef H_LScratchWidget
#define H_LScratchWidget

#include <QtWidgets>

class EScratchSwatch : public QWidget
{
    Q_OBJECT
public:
    EScratchSwatch( QWidget *pParent );

    void setImage( const QImage &image );

protected:
    void paintEvent( QPaintEvent *pEvent );

private:
    QImage image;
};


class LScratchWidget : public QWidget
{
    Q_OBJECT
public:
    LScratchWidget( QWidget *pParent );

    void setMax( int );

    QImage getImage();

    void doAppend( const QImage & );                    /*!< an image to paste and for EScratchSwatch   */
    void doAppend( const QString &, const QImage & );   /*!< xml to paste and image for EScratchSwatch  */
    void doClear();
    void doEnableAdd( bool b = true );

signals:
    void signalAdd();
    void signalPaste( const QVariant & );

protected:
    QVector<QImage>     vectorImages;
    QVector<QVariant>   vectorData;

    EScratchSwatch *    pSwatch;
    QSlider *           pSlider;
    QToolButton *pAdd;
    QToolButton *pRemove;
    QToolButton *pPaste;        // ":W/paste", ":DR/Draw", ":PA/Paint"
    int nMax = 10;

    void setPasteIcon( int n );

protected slots:
    void slotSlider( int );
    void slotRemove();
    void slotPaste();
};

#endif 

