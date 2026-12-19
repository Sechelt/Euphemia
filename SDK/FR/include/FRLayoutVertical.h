#ifndef H_FRLayoutVertical
#define H_FRLayoutVertical

#include "FRLayoutLinear.h"

/*!
 * \brief Manages layout in a single column of cells.
 * 
 * \sa FRLayoutHorizontal
 * \sa FRLayout
 * \author pharvey (2026-02-19)
 */
class FRLayoutVertical : public FRLayoutLinear
{
    Q_OBJECT
public:
    explicit FRLayoutVertical( ADObject *pObjectParent, const QString &stringName = QString() );
    virtual ~FRLayoutVertical();
 
    virtual QPixmap         getIcon();
    virtual QString         getFriendlyClassName() { return tr( "Layout Vertical" ); }

    virtual void paintAt( QPainter *pPainter, const QPointF &pointPos );

protected:
    virtual CBD::EdgeCenters    getEdge( const FRLayoutContentIndex &indexContent, const QPointF &pointItem );
    virtual QPointF             getEdgePoint( const FRLayoutContentIndex &indexContent, CBD::EdgeCenters nEdge );

    virtual bool doInsert( DRectangleBase *p, FRLayoutContentIndex indexCell, CBD::EdgeCenters nEdge );

    virtual void doLayout();
    virtual void doInitLayout();
    virtual void doUpdateCellHeights();
    virtual void doShrinkCells( qreal nAdjust, bool bStretch );
    virtual void doExpandCells( qreal nAdjust, bool bStretch );

    virtual int getIndex( const FRLayoutContentIndex & );
};
 
#endif


