#ifndef H_FRTimeEdit
#define H_FRTimeEdit

#include "FRObject.h"

class FRForm;

class FRTimeEdit : public FRWidget
{
    Q_OBJECT
public:

    explicit FRTimeEdit( FRForm *pForm, const QString &stringName = QString() );
    virtual ~FRTimeEdit();

    virtual QPixmap         getIcon() override;
    virtual QString         getFriendlyClassName() override { return tr( "Time Edit" ); }

    virtual void doCreateObject( FRFormEditorCanvas *pParent ) override;
};


#endif


