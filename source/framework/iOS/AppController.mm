#import <UIKit/UIKit.h>
#import <framework/iOS/AppController.h>

using namespace gr;

@implementation AppController

void updateScrFunc() //38-49
{
	UIApplication* uiApp = [UIApplication sharedApplication]; //40

	if ([[uiApp delegate] isKindOfClass:[AppController class]]) //44
	{
		AppController* app = (AppController*)[uiApp delegate]; //46
		[app present]; //47
	}
}

- (NSUInteger)application:(UIApplication *)application supportedInterfaceOrientationsForWindow:(UIWindow *)window //51
{
	if ([[UIDevice currentDevice] respondsToSelector:@selector(userInterfaceIdiom)] && [UIDevice currentDevice].userInterfaceIdiom == UIUserInterfaceIdiomPad)
		return UIInterfaceOrientationMaskAll;

	return UIInterfaceOrientationMaskAllButUpsideDown;
}

OrientationType convertDeviceOrientation(UIDeviceOrientation orientation) //83
{
	return orientation - 1;
}

- (BOOL) isAllowedContextOrientation:(Context::OrientationType)orientation //102 | Correct?
{
	bool allowedOrientation = std::find(m_config.autoOrientations.begin(), m_config.autoOrientations.end(), orientation) != m_config.autoOrientations.end(); //102

	return allowedOrientation && (orientation != ORIENTATION_180 || ([[UIDevice currentDevice]
                respondsToSelector:@selector(userInterfaceIdiom)] &&
             [UIDevice currentDevice].userInterfaceIdiom !=
                UIUserInterfaceIdiomPhone));
}

- (BOOL) isAllowedDeviceOrientation:(UIDeviceOrientation)orientation //116 | Correct?
{
	bool allowedRotation = false; //118

	if (orientation >= 1 && orientation <= 4)
	{
		Context::OrientationType contextOrientation = convertDeviceOrientation(); //122
		allowedRotation = [self isAllowedContextOrientation:contextOrientation];
	}

	return allowedRotation;
}

- (void) applicationDidFinishLaunching:(UIApplication)application //130 | TODO
{
	/*
	m_mainLoop = 0; //132
	m_displayLink = 0; //133
	m_allowUpdate = true; //134
	m_insideUpdate = false; //135

	m_useDisplayLink = [[[UIDevice currentDevice] systemVersion] floatValue] >= 3.2f; //138

	AudioSessionSetActive(false); //148

	CGRect rect = [UIScreen mainScreen].bounds; //151

	float scale = 1.0f; //154

	if ([[[UIDevice currentDevice] systemVersion] floatValue] >= 4.0f)
		scale = [UIScreen mainScreen].scale;

	float widthInPixels = rect.size.width * scale; //161
	float heightInPixels = rect.size.width * height; //162

	m_os = new iOSInterface(); //164

	UIDevice* device = [UIDevice currentDevice]; //167
	[device beginGeneratingDeviceOrientationNotifications]; //168
	NSNotificationCenter* nc = [NSNotificationCenter defaultCenter]; //169
	[nc addObserver:self selector:@selector(orientationChanged:) name:UIDeviceOrientationDidChangeNotification object:device]; //170

	NSArray* paths = NSSearchPathForDirectoriesInDomains(NSDocumentDirectory, NSUserDomainMask, YES); //173
	NSString* documentsDirectory = [paths objectAtIndex:0]; //174
	std::string appDataDirectory = std::string([documentsDirectory UTF8String]); //175
	if (!appDataDirectory.empty()) //176
	{
		appDataDirectory.push_back('/') //178
	}
	detail::setAppdataPath(appDataDirectory); //180

	NSSearchPathForDirectoriesInDomains(NSCachesDirectory, NSUserDomainMask, YES) //183
	NSString* cacheDirectoryString = [paths objectAtIndex:0]; //184
	std::string cacheDirectory = std::string([cacheDirectoryString UTF8String]); //185
	if (!cacheDirectory.empty()) //186
	{
		cacheDirectory.push_back('/') //188
	}

	detail::setFileCachePath(cacheDirectory); //191

	NSString* dataDirectory = [[NSBundle mainBundle] bundlePath]; //207
	std::string bundlePath = [dataDirectory UTF8String]; //208
	if (!bundlePath.empty()) //209
	{
		bundlePath.push_back('/') //211
	}
	detail::setBundlePath(bundlePath); //213

	m_config.width = widthInPixels; //216
	m_config.height = heightInPixels; //217
	//m_config.orientation = convertDeviceOrientation(); //218
	framework::configure(m_config, m_os); //219

	if (!self.config.autoOrientations.empty() && //222
        ![self isAllowedContextOrientation:self.config.orientation]) {
        self.config.orientation = self.config.autoOrientations.front();
    }

	//[0] //227

	//m_window


	if (contentView.selectedRenderer == 1) //251
	{
		m_context = gles2::GL_createContext(m_config.width, m_config.height, m_config.orientation, updateScrFunc); //253
	}

	[m_viewController setContext:m_context]; //261

	[m_window makeKeyAndVisible]; //277

	framework::init(m_os, m_context); //280

	m_app->init(); //283*/
}

//namespace
//{
//	void useBasicGamepadControls() //294
//	{
//	}
//}

//322

- (void) controllerDiscovered : (NSNotification*)connectedNotification //383
{
	if ([connectedNotification object])
	{
		GCController* controller = connectedNotification.object; //386

		//useBasicGamepadControls //288
		//useExtendedGamepadControls //390
	}
}

- (BOOL) application:(UIApplication*)application openURL:(NSURL*)url sourceApplication:(NSString)sourceApplication annotation:(id)annotation //394
{
	if (m_app)
	{
		[applicationDidFinishLaunching:application]; //399
	}

	NSString* urlStr = [url absoluteString]; //402
	m_app->loadFromUrl([urlStr UTF8String]) //403

	return YES;
}

- (BOOL) application:(UIApplication*)application didFinishLaunchingWithOptions:(NSDictionary*)launchOptions //408 | TODO
{
	/*[application setApplicationBadgeNumber:0]; //410

	if ([self respondsToSelector:@selector(registerDefaultsFromSettingsBundle)]) //414
        [self performSelector:@selector(registerDefaultsFromSettingsBundle)]; //415

	if ([self respondsToSelector:@selector(handleAppSpecificLaunchingOptions)]) //420
        [self performSelector:@selector(handleAppSpecificLaunchingOptions:) widthObject:launchOptions]; //421

	[self applicationDidFinishLaunching:application]; //425

	if (LocalNotifications::isSupported()) //428
		[launchOptions objectForKey:UIApplicationLaunchOptionsLocalNotificationKey]; //429

	UILocalNotification* localNotif; //431

	NSDictionary* userInfo = [launchOptions objectForKey:UIApplicationLaunchOptionsRemoteNotificationKey]; //437

	if (!userInfo)
	{
		[self application:application didReceiveRemoteNotification:userInfo]; //441
	}*/

	return YES; //444
}

- (void) application:(UIApplication*)application didReceiveLocalNotification:(UILocalNotification*)notif //450-458
{
	[application setApplicationIconBadgeNumber:0]; //452

	std::string eventName = LocalNotificationsImpl::getEventName(notif); //455
	if (!eventName.empty()) //456
		LocalNotificationsImpl::notifyListeners(eventName); //457
}

- (void) application:(NSData*)token didRegisterForRemoteNotificationsWithDeviceToken:(UIApplication*)application //461-478
{
	std::string tokenAsHex; //465

	if (token)
	{
		const char* buffer = [token bytes]; //469
		NSUInteger length = [token length]; //470

		tokenAsHex = Base16::encode(std::string(buffer, length)); //472
	}

	detail::remoteNotificationTokenReceived(&tokenAsHex); //477
}

- (void) application:(NSError*)error didFailToRegisterForRemoteNotificationsWithError:(UIApplication*)application //481-486
{
	std::string errorMessage([[error localizedDescription] UTF8String]); //483

	LANG_LOG_ERROR("AppController", "Push notification registration failed: %s", errorMessage.c_str()); //485
}

- (void) application:(UIApplication*)application didReceiveRemoteNotification:(NSDictionary*)userInfo //490-499
{
	[application setApplicationIconBadgeNumber:0]; //494

	std::string payloadAsJSON = dictionaryToJSON(userInfo); //496

	LocalNotificationsImpl::notifyListeners(payloadAsJSON); //498
}