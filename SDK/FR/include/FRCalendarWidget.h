#ifndef H_FRCalendarWidget
#define H_FRCalendarWidget

#include "FRObject.h"

class FRForm;

class FRCalendarWidget : public FRWidget
{
    Q_OBJECT
public:

    explicit FRCalendarWidget( FRForm *pForm, const QString &stringName = QString() );
    virtual ~FRCalendarWidget();

    virtual QPixmap         getIcon() override;
    virtual QString         getFriendlyClassName() override { return tr( "Calendar Widget" ); }

    virtual void doCreateObject( FRFormEditorCanvas *pParent ) override;
};


#endif


