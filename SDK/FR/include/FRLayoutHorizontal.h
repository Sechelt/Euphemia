#ifndef H_FRLayoutHorizontal
#define H_FRLayoutHorizontal

#include "FRLayoutLinear.h"

/*!
 * \brief Manages layout in a single row of cells.
 * 
 * \sa FRLayoutVertical 
 * \sa FRLayout
 * \author pharvey (2026-02-19)
 */
class FRLayoutHorizontal : public FRLayoutLinear
{
    Q_OBJECT
public:
    explicit FRLayoutHorizontal( ADObject *pObjectParent, const QString &stringName = QString() );
    virtual ~FRLayoutHorizontal();
 
    virtual QPixmap         getIcon();
    virtual QString         getFriendlyClassName() { return tr( "Layout Horizontal" ); }

    virtual void paintAt( QPainter *pPainter, const QPointF &pointPos );

protected:
    virtual CBD::EdgeCenters    getEdge( const FRLayoutContentIndex &indexContent, const QPointF &pointItem );
    virtual QPointF             getEdgePoint( const FRLayoutContentIndex &indexContent, CBD::EdgeCenters nEdge );

    virtual bool doInsert( DRectangleBase *p, FRLayoutContentIndex indexCell, CBD::EdgeCenters nEdge );

    virtual void doLayout();
    virtual void doInitLayout();
    virtual void doUpdateCellWidths();
    virtual void doShrinkCells( qreal nAdjust, bool bStretch );
    virtual void doExpandCells( qreal nAdjust, bool bStretch );

    virtual int getIndex( const FRLayoutContentIndex & );
};
 
#endif


