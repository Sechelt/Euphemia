#ifndef H_FRSpacerVertical
#define H_FRSpacerVertical

#include "FRSpacer.h"

class FRSpacerVertical : public FRSpacer
{
    Q_OBJECT
public:
    explicit FRSpacerVertical( ADObject *pObjectParent, const QString &stringName = QString() );
    virtual ~FRSpacerVertical();

    virtual QPixmap             getIcon();
    virtual QString             getFriendlyClassName() { return tr( "Spacer Vertical" ); }

    virtual void paintAt( QPainter *pPainter, const QPointF &pointPos );
};

#endif


