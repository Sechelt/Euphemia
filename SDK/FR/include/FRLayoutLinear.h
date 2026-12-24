#ifndef H_FRLayoutLinear
#define H_FRLayoutLinear

#include "FRLayout.h"

class FRLayoutLinear : public FRLayout
{
    Q_OBJECT
public:

    explicit FRLayoutLinear( FRForm *pForm, const QString &stringName = QString() );
    virtual ~FRLayoutLinear();

    virtual QString getFriendlyClassName() override { return tr( "Layout Linear" ); }
};
 
#endif


