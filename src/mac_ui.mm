#import <AppKit/AppKit.h>
#include "map.h"
#include <algorithm>
#include <array>
#include <cmath>

static NSColor *ink() { return [NSColor colorWithSRGBRed:.15 green:.23 blue:.18 alpha:1]; }
static NSColor *paper() { return [NSColor colorWithSRGBRed:.95 green:.91 blue:.81 alpha:1]; }
static NSColor *orange() { return [NSColor colorWithSRGBRed:.70 green:.31 blue:.15 alpha:1]; }
static NSString *townName(int town) {
    auto text = locToString(town);
    std::replace(text.begin(), text.end(), '-', ' ');
    return [NSString stringWithUTF8String:text.c_str()];
}
static constexpr std::array<std::array<double, 2>, 13> positions{{
    {.72,.44}, {.88,.48}, {.74,.27}, {.60,.14}, {.40,.14},
    {.43,.44}, {.29,.60}, {.12,.64}, {.12,.80}, {.36,.88},
    {.55,.75}, {.81,.81}, {.77,.65}
}};
// Display-only connections matching World::World() in map.cpp.
// The shared World model remains authoritative for routing and movement.
static constexpr std::array<std::array<int, 2>, 15> roadConnections{{
    {0,1}, {0,2}, {2,3}, {3,4}, {4,5}, {5,0}, {5,6}, {6,7},
    {7,8}, {8,9}, {8,10}, {9,10}, {10,11}, {11,12}, {12,0}
}};

@class GameController;
@interface PaperView : NSView
@end
@implementation PaperView
- (BOOL)isFlipped { return YES; }
- (void)drawRect:(NSRect)rect { [paper() setFill]; NSRectFill(self.bounds); }
@end

@interface MapView : PaperView
@property(nonatomic, weak) GameController *controller;
@end

@interface GameController : NSObject <NSApplicationDelegate> {
@public
    World world;
    int destination;
    std::vector<int> route;
    std::vector<int> history;
}
@property(nonatomic, strong) NSWindow *window;
@property(nonatomic, strong) MapView *mapView;
@property(nonatomic, strong) NSPopUpButton *picker;
@property(nonatomic, strong) NSTextField *current;
@property(nonatomic, strong) NSTextField *path;
@property(nonatomic, strong) NSTextField *historyText;
@property(nonatomic, strong) NSTextField *status;
@property(nonatomic, strong) NSButton *travelButton;
@property(nonatomic, strong) NSButton *backButton;
- (void)selectTown:(int)town;
- (void)refresh;
@end

@implementation MapView
- (NSPoint)pointForTown:(int)town {
    return NSMakePoint(22 + positions[town][0] * (self.bounds.size.width - 44),
                       10 + positions[town][1] * (self.bounds.size.height - 30));
}
- (void)drawRect:(NSRect)rect {
    [super drawRect:rect];
    auto controller = self.controller;
    if (!controller) return;
    [[NSColor colorWithSRGBRed:.61 green:.56 blue:.40 alpha:.19] setStroke];
    NSBezierPath *contours = [NSBezierPath bezierPath];
    contours.lineWidth = .75;
    for (int band=0; band<20; ++band) {
        for (int x=0; x<=self.bounds.size.width; x+=4) {
            double u=x/self.bounds.size.width;
            double y=self.bounds.size.height*(band/19.0+.05*std::sin(u*11+band*.21)+.025*std::sin(u*23-band*.11));
            if (!x) [contours moveToPoint:NSMakePoint(x,y)];
            else [contours lineToPoint:NSMakePoint(x,y)];
        }
    }
    [contours stroke];
    NSBezierPath *roads = [NSBezierPath bezierPath];
    roads.lineWidth=1.5;
    for (const auto& edge:roadConnections) {
        [roads moveToPoint:[self pointForTown:edge[0]]];
        [roads lineToPoint:[self pointForTown:edge[1]]];
    }
    [[NSColor colorWithSRGBRed:.53 green:.50 blue:.40 alpha:1] setStroke];
    [roads stroke];
    NSBezierPath *trip = [NSBezierPath bezierPath];
    trip.lineWidth=4; trip.lineCapStyle=NSLineCapStyleRound;
    for (size_t i=1;i<controller->route.size();++i) {
        [trip moveToPoint:[self pointForTown:controller->route[i-1]]];
        [trip lineToPoint:[self pointForTown:controller->route[i]]];
    }
    [orange() setStroke]; [trip stroke];
    for (int i=0;i<13;++i) {
        NSPoint p=[self pointForTown:i];
        bool here=i==controller->world.getPlayerPosition();
        bool selected=i==controller->destination && !here;
        double radius=here||selected?7:4.5;
        NSBezierPath *dot=[NSBezierPath bezierPathWithOvalInRect:NSMakeRect(p.x-radius,p.y-radius,radius*2,radius*2)];
        [[NSColor colorWithSRGBRed:.99 green:.97 blue:.90 alpha:1] setFill]; [dot fill];
        [(here?ink():(selected?orange():[NSColor colorWithWhite:.45 alpha:1])) setStroke];
        dot.lineWidth=here?4:2; [dot stroke];
        NSDictionary *attrs=@{NSFontAttributeName:[NSFont boldSystemFontOfSize:12],
            NSForegroundColorAttributeName:ink(), NSStrokeColorAttributeName:paper(), NSStrokeWidthAttributeName:@(-5)};
        NSString *name=townName(i);
        NSSize size=[name sizeWithAttributes:attrs];
        bool above=i==2||i==3||i==4||i==10||i==0;
        [name drawAtPoint:NSMakePoint(p.x-size.width/2,p.y+(above?-25:12)) withAttributes:attrs];
    }
}
- (void)mouseDown:(NSEvent *)event {
    NSPoint p=[self convertPoint:event.locationInWindow fromView:nil];
    for (int i=0;i<13;++i) {
        NSPoint q=[self pointForTown:i];
        if (std::hypot(p.x-q.x,p.y-q.y)<=16) { [self.controller selectTown:i]; return; }
    }
}
@end

static NSTextField *addLabel(NSView *parent, NSString *text, NSRect frame, CGFloat size, BOOL bold) {
    NSTextField *label=[NSTextField wrappingLabelWithString:text];
    label.frame=frame;
    label.font=bold?[NSFont boldSystemFontOfSize:size]:[NSFont systemFontOfSize:size];
    label.textColor=ink();
    label.selectable=YES;
    [parent addSubview:label];
    return label;
}

@implementation GameController
- (void)applicationDidFinishLaunching:(NSNotification *)notification {
    destination=2;
    NSMenu *menu=[NSMenu new];
    NSMenuItem *appItem=[NSMenuItem new]; [menu addItem:appItem];
    NSMenu *submenu=[NSMenu new];
    [submenu addItemWithTitle:@"Quit Eastern Washington" action:@selector(terminate:) keyEquivalent:@"q"];
    appItem.submenu=submenu; NSApp.mainMenu=menu;
    self.window=[[NSWindow alloc] initWithContentRect:NSMakeRect(0,0,1120,690)
        styleMask:NSWindowStyleMaskTitled|NSWindowStyleMaskClosable|NSWindowStyleMaskMiniaturizable
        backing:NSBackingStoreBuffered defer:NO];
    self.window.title=@"Finding Something to Do — Eastern Washington";
    self.window.releasedWhenClosed=NO;
    PaperView *root=[[PaperView alloc] initWithFrame:NSMakeRect(0,0,1120,690)];
    self.window.contentView=root;
    NSBox *header=[[NSBox alloc] initWithFrame:NSMakeRect(0,0,1120,112)];
    header.boxType=NSBoxCustom; header.borderWidth=0;
    header.fillColor=ink(); [root addSubview:header];
    NSTextField *region=addLabel(root,@"EASTERN WASHINGTON",NSMakeRect(28,18,650,22),12,YES);
    region.textColor=[NSColor colorWithSRGBRed:.90 green:.82 blue:.63 alpha:1];
    NSTextField *title=addLabel(root,@"Finding Something to Do",NSMakeRect(28,45,740,46),31,NO);
    title.font=[NSFont fontWithName:@"Georgia" size:31]; title.textColor=paper();
    NSTextField *caption=addLabel(root,@"CURRENT TOWN",NSMakeRect(852,24,240,20),11,YES);
    caption.textColor=paper();
    self.current=addLabel(root,@"",NSMakeRect(852,49,240,32),23,YES);
    self.current.textColor=paper();
    addLabel(root,@"Road map",NSMakeRect(28,131,710,30),21,YES);
    self.mapView=[[MapView alloc] initWithFrame:NSMakeRect(18,169,755,458)];
    self.mapView.controller=self; [root addSubview:self.mapView];
    addLabel(root,@"Click a town to plan a trip. Green: current town. Orange: selected route.",NSMakeRect(28,642,740,32),12,NO);
    addLabel(root,@"Plan a trip",NSMakeRect(804,132,285,32),21,YES);
    addLabel(root,@"Destination",NSMakeRect(804,181,285,22),13,YES);
    self.picker=[[NSPopUpButton alloc] initWithFrame:NSMakeRect(800,208,292,30) pullsDown:NO];
    for (int i=0;i<13;++i) [self.picker addItemWithTitle:townName(i)];
    [self.picker selectItemAtIndex:destination];
    [self.picker setAccessibilityLabel:@"Destination"];
    self.picker.target=self; self.picker.action=@selector(destinationChanged:); [root addSubview:self.picker];
    addLabel(root,@"Shortest route",NSMakeRect(804,264,285,22),13,YES);
    self.path=addLabel(root,@"",NSMakeRect(804,293,280,98),15,NO);
    self.travelButton=[NSButton buttonWithTitle:@"Travel" target:self action:@selector(travel:)];
    self.travelButton.frame=NSMakeRect(800,397,140,36); [root addSubview:self.travelButton];
    self.backButton=[NSButton buttonWithTitle:@"Backtrack" target:self action:@selector(backtrack:)];
    self.backButton.frame=NSMakeRect(946,397,146,36); [root addSubview:self.backButton];
    addLabel(root,@"Travel history",NSMakeRect(804,467,285,28),18,YES);
    self.historyText=addLabel(root,@"",NSMakeRect(804,505,280,96),14,NO);
    self.status=addLabel(root,@"Choose a town, then click Travel.",NSMakeRect(804,620,280,50),13,NO);
    [self refresh]; [self.window center]; [self.window makeKeyAndOrderFront:nil];
    [NSApp activateIgnoringOtherApps:YES];
}
- (void)refresh {
    int current=world.getPlayerPosition();
    route=world.pathfind(current,destination);
    std::reverse(route.begin(),route.end());
    route.erase(std::unique(route.begin(),route.end()),route.end());
    NSMutableArray<NSString *> *names=[NSMutableArray new];
    for (int town:route) [names addObject:townName(town)];
    self.current.stringValue=townName(current);
    self.path.stringValue=current==destination?@"You’re already here.":[names componentsJoinedByString:@" → "];
    self.travelButton.enabled=current!=destination;
    self.backButton.enabled=!history.empty();
    [names removeAllObjects];
    for (auto town=history.rbegin();town!=history.rend()&&town-history.rbegin()<4;++town) [names addObject:townName(*town)];
    self.historyText.stringValue=names.count?[names componentsJoinedByString:@"\n"]:@"No previous towns yet.";
    self.mapView.needsDisplay=YES;
}
- (void)selectTown:(int)town {
    if (town<0||town>=13) return;
    destination=town; [self.picker selectItemAtIndex:town]; self.status.stringValue=@""; [self refresh];
}
- (void)destinationChanged:(id)sender { [self selectTown:(int)self.picker.indexOfSelectedItem]; }
- (void)travel:(id)sender {
    // Follow the route one road at a time to respect World::movePlayer's
    // adjacency checks. Each intermediate town is recorded for backtracking.
    const auto trip=route;
    for (size_t step=1;step<trip.size();++step) {
        int previous=world.getPlayerPosition();
        world.movePlayer(trip[step]);
        if (world.getPlayerPosition()!=trip[step]) {
            self.status.stringValue=@"That road is unavailable. Please choose another destination.";
            [self refresh];
            return;
        }
        if (previous!=world.getPlayerPosition()) history.push_back(previous);
    }
    self.status.stringValue=[NSString stringWithFormat:@"Arrived in %@.",townName(world.getPlayerPosition())]; [self refresh];
}
- (void)backtrack:(id)sender {
    int departed=world.getPlayerPosition();
    if (!world.backtrackPlayer()) { self.status.stringValue=@"No previous town to backtrack to."; return; }
    if (!history.empty()) history.pop_back();
    destination=departed; [self.picker selectItemAtIndex:departed];
    self.status.stringValue=[NSString stringWithFormat:@"Backtracked to %@.",townName(world.getPlayerPosition())]; [self refresh];
}
- (BOOL)applicationShouldTerminateAfterLastWindowClosed:(NSApplication *)sender { return YES; }
@end

int main(int argc, const char *argv[]) {
    @autoreleasepool {
        NSApplication *app=[NSApplication sharedApplication];
        app.appearance=[NSAppearance appearanceNamed:NSAppearanceNameAqua];
        [app setActivationPolicy:NSApplicationActivationPolicyRegular];
        GameController *controller=[GameController new]; app.delegate=controller;
        [app run];
    }
    return 0;
}
