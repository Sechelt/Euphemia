#ifndef H_FRPushButton
#define H_FRPushButton

#include "FRObject.h"

class FRForm;

class FRPushButton : public FRObject
{
    Q_OBJECT
public:

    explicit FRPushButton( FRForm *pForm, const QString &stringName = QString() );
    virtual ~FRPushButton();

    virtual void setName( const QString &stringName ) override;
    virtual void setCode( const QString &stringCode ) override;
    virtual void setComment( const QString &stringComment ) override;
    virtual void setProxy( DGraphicsProxyItem *p ) override;

    virtual QPixmap getIcon() override;
};


#endif


