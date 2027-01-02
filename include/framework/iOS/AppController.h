#import <UIKit/UIKit.h>

#import <framework/App.h>

@class App;
@class MyEAGLView;
@class MyEAGLViewController;
@class IOSOSInterface;

@interface AppController : NSObject<UIApplicationDelegate> //25
{
	UIWindow* m_window; //28
	MyEAGLView* m_contentView; //29
	MyEAGLViewController* m_viewController; //30
	lang::Ptr<gr::Context> m_context; //31
	NSThread* m_mainLoop; //32 | According to https://github.com/iAdam1n/App-Headers/blob/master/Angry%20Birds/v7.0.0/AppController.h this is set to lang's equivalent, correct?
	id m_displayLink; //33
	int64_t m_oldtime; //34
	CADisplayLink* m_useDisplayLink; //35 | Correct or use id?
	framework::App* m_app; //36
	framework::IOSOSInterface* m_os; //37
	framework::App::Configuration m_config; //38
	BOOL m_allowUpdate; //39
	BOOL m_insideUpdate; //40
}

@property(nonatomic, retain) IBOutlet UIWindow* m_window;
@property(nonatomic, retain) IBOutlet MyEAGLView* m_contentView;
@property(nonatomic, retain) IBOutlet MyEAGLViewController* m_viewController;

void updateScrFunc();

- (NSUInteger) application:(UIApplication*)application supportedInterfaceOrientationsForWindow : (UIWindow*)window;
- (BOOL) isAllowedDeviceOrientation:(UIDeviceOrientation)orientation
- (void) controllerDiscovered : (NSNotification*)connectedNotification;
-(BOOL)application:(UIApplication*)application openURL : (NSURL*)url sourceApplication : (NSString)sourceApplication annotation : (id)annotation;
-(BOOL)application:(UIApplication*)application didFinishLaunchingWithOptions : (NSDictionary*)launchOptions;

@end