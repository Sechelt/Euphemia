#ifndef H_FRSpacer
#define H_FRSpacer

#include "DRectangleBase.h"

/*!
 * \brief Base class for all spacers. 
 *  
 * Spacers are used by layouts to add spacing among the objects.  
 *  
 * Qt Definitions 
 *  
 * Strut - a spacer with a minimum size ie addSpacing()
 * Stretch - a spacer which stretchs based upon a weight ie addStretch()
 *  
 * \author pharvey (9/10/20)
 */
class FRSpacer : public DRectangleBase
{
    Q_OBJECT
public:
    enum SizeTypes
    {
        SizeExpanding,
        SizeFixed
    };
    explicit FRSpacer( ADObject *pObjectParent, const QString &stringName = QString() );
    virtual ~FRSpacer();

    virtual void setSizeType( SizeTypes n );

    virtual AWDataWidget *  getObjectWidget( QWidget *pWidgetParent = nullptr );
    virtual AWPropWidget *  getPropWidget( QWidget *pWidgetParent = nullptr );
    virtual SizeTypes       getSizeType() { return nSizeType; }

    virtual QDomElement doSave( QDomDocument *pdomDoc, QDomElement *pdomElemParent );
    virtual bool doLoad( QDomElement *pdomElem );

signals:
    void signalChangedSizeType( FRSpacer::SizeTypes );

public slots:
    virtual void slotSizeType( FRSpacer::SizeTypes );

protected:
    SizeTypes nSizeType;

    virtual void doHandleMove( DHandle *pHandle, const QPointF &pointScenePos );
    virtual void doHandlesCreate();
    virtual void doHandlesDelete();
    virtual void doHandlesSync();
};

#endif


