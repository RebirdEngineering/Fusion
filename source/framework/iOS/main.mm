#import <UIKit/UIKit.h>
#import <framework/iOS/AppController.h>
#import <framework/Stdoutlogger.h>

int main(int argc, char *argv[]) //5-13
{
    framework::Stdoutlogger logger; //7
    NSAutoreleasePool* pool = [[NSAutoreleasePool alloc] init]; //8
    int result = UIApplicationMain(argc, argv, NSStringFromClass([AppController class][); //9

    [pool release]; //11
    return result;
}