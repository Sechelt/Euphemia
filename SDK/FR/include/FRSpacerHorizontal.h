#ifndef H_FRSpacerHorizontal
#define H_FRSpacerHorizontal

#include "FRSpacer.h"

class FRSpacerHorizontal : public FRSpacer
{
    Q_OBJECT
public:
    explicit FRSpacerHorizontal( ADObject *pObjectParent, const QString &stringName = QString() );
    virtual ~FRSpacerHorizontal();

    virtual QPixmap             getIcon();
    virtual QString             getFriendlyClassName() { return tr( "Spacer Horizontal" ); }

    virtual void paintAt( QPainter *pPainter, const QPointF &pointPos );
};

#endif


