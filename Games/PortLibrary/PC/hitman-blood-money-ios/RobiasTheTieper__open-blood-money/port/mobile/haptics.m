#import "mobile/haptics.h"
#import <UIKit/UIKit.h>

static void FireIosHaptic(int lStrength)
{
    static UISelectionFeedbackGenerator *s_pSelection;
    static UIImpactFeedbackGenerator *s_pLight;
    static UIImpactFeedbackGenerator *s_pMedium;
    if (lStrength <= TOUCH_HAPTIC_TICK) {
        if (!s_pSelection)
            s_pSelection = [[UISelectionFeedbackGenerator alloc] init];
        [s_pSelection selectionChanged];
        [s_pSelection prepare];
    } else if (lStrength == TOUCH_HAPTIC_TAP) {
        if (!s_pLight)
            s_pLight = [[UIImpactFeedbackGenerator alloc] initWithStyle:UIImpactFeedbackStyleLight];
        [s_pLight impactOccurred];
        [s_pLight prepare];
    } else {
        if (!s_pMedium)
            s_pMedium = [[UIImpactFeedbackGenerator alloc] initWithStyle:UIImpactFeedbackStyleMedium];
        [s_pMedium impactOccurred];
        [s_pMedium prepare];
    }
}

void MobileTriggerHaptic(int lStrength)
{
    if ([NSThread isMainThread]) {
        FireIosHaptic(lStrength);
    } else {
        dispatch_async(dispatch_get_main_queue(), ^{
          FireIosHaptic(lStrength);
        });
    }
}
