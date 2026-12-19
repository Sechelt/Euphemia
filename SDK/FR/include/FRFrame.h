#ifndef H_FRFrame
#define H_FRFrame

#include "FRObject.h"

class FRForm;

class FRFrame : public FRWidget
{
    Q_OBJECT
public:

    explicit FRFrame( FRForm *pForm, const QString &stringName = QString() );
    virtual ~FRFrame();

    virtual QPixmap         getIcon() override;
    virtual QString         getFriendlyClassName() override { return tr( "Frame" ); }

    virtual void doCreateObject( FRFormEditorCanvas *pParent ) override;
};


#endif


