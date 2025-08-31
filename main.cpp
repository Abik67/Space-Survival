#include<windows.h>
#include <GL/gl.h>
#include <GL/glut.h>
#include <math.h>
#include<Mmsystem.h>                   //To Use Sound
#include <string>

                 //Use String
                     //Use String
///..........................................VARIABLE....................................................///


float bspd=0.02; // block dx value

char name[25];

float b1x=50.0,b1y=0;//block 1 init position

float hm=0.0;//copter moving dy value

int i=0,sci=1;
float scf=1; // for increment score score_int score_flag

char scs[20],scfs[20],slevel[20];
//to store score_string using itoa() and level as well

int level=1,lflag=1,wflag=1; //level_flag & welcome_flag init w/ 1

// For Windmill
const double PI = 3.141592654;

int frameNumber = 0;


///System///
int DisplaySizeX = 50;
int DisplaySizeY = 30;

///Animations///
//Background
GLfloat BackgroundPosition = 0;
GLfloat BackgroundMoveSpeed = 0.185f;
GLfloat FinalDestination =0;
bool isProcessing = false;

GLfloat CarPosition = -70;
GLfloat CarMoveSpeed = 0.35f;
GLfloat CarAngle = 0;

GLfloat LorryPosition = 70;
GLfloat LorryMoveSpeed = 0.35f;
GLfloat LorryAngle = 0;



//1st Display
bool isFirstDisplay=false;
bool isControlsInfo=false;
bool isRocketinGround=false;
bool chngeDisplay = false;
///pause sound

bool isSound =true;
 bool paused = false;

//GameOver
bool isGameOver = false;

//Cloud
GLfloat CloudSize = 1;
GLfloat CloudSizeChanger = 0.0025;
bool isCloudSmall = false;

//Stars
GLfloat StarsPosition = 0;
GLfloat StarsMoveSpeed = 0.05f;
GLfloat StarsAngel = 0;
//WindmillRotate Ange

GLfloat WindmillRotateAngle= 0;
GLfloat WindmillSpinSpeed = 0.05f;


//Rocket
GLfloat RocketPosition = 0;
GLfloat RocketMoveSpeed = 0.15f;
GLfloat RocketMovemenetSpeed = 0.08f;

GLfloat RocketAngle = 0;
GLfloat RocketSpinSpeed = 0.35f;
GLfloat RocketSize = 1;
GLfloat RocketSizeChanger = 0.001;

bool isRocketinGalaxy = false;
bool canRocketControl = false;
//Rocket Controls
GLfloat RocketPositionY = 0;


//Rocket Extra Animation


GLfloat RocketWindowAngle = 0;
GLfloat RocketWindowSpinSpeed = 0.35f;
GLfloat RocketWindowSpinSpeedFixed = 0.35f;

//Rocket Smoke


GLfloat RocektSmokeSize = 0.25;
GLfloat RocektSmokeSizeChanger = 0.005;
bool isStartRocketSmoke = false;


//Asteroid Fire

GLfloat AsteroidFireSize = 0.25;
GLfloat AsteroidSizeChanger = 0.005;
bool isAsteroidStart = false;



// Crased
bool isRocketCrashed = false;


//Asteroids
GLfloat AsteroidPosition = 10;
GLfloat AsteroidPosition2 = 80;
GLfloat AsteroidPosition3 = 140;
GLfloat AsteroidMoveSpped = 0.15f;
GLfloat AsteroidMoveSpped2 = 0.15f;
GLfloat AsteroidMoveSpped3 = 0.15f;


//Big Planet

GLfloat BigPlanetPosition = 210;

//GLfloat BigPlanetPosition = 110;

GLfloat BigPlanetMoveSpeed = 0.12f;

//Small Planet
GLfloat SmallPlanetPosition = 150;
GLfloat SmallPlanetMoveSpeed = 0.12f;


// NASA Circle

GLfloat NasaCircleAngle = 0;
GLfloat NasaCircleSpinSpeed = 0.35f;
///....................................USABLE FUNCTION...................................................///

///Circle///
void Circle(float radius,int steps,float X,float Y,int CC1,int CC2=0,int CC3=0,int CC4=0)
{

    float Radius = radius;              //Circle's Radius
    int Steps = steps;                  //Increase to get Smooth Circle
    float Pi=3.1416f;                   //PI
    glPushMatrix();
    glTranslatef(X, Y, 0);              //Move Circle Along Axes
    glBegin(GL_POLYGON);
    if(CC2 == 0 && CC3 == 0 && CC4 == 0) glColor3ub(CC1,CC1,CC1);  //Static Color
    else glColor4ub(CC1,CC2,CC3,CC4);         //Dynamic Color
    for(int i=0;i<Steps;i++)
        {
            float A=(i*2*Pi)/Steps;
            float x = Radius * cos(A);
            float y = Radius * sin(A);
            glVertex2f(x,y);
        }
    glEnd();
    glPopMatrix();
}
///Circle Points///
void CirclePoints(float radius,int steps,float X,float Y,int PointSize,int ColorCode)
{

    float Radius = radius;              //Circle's Radius
    int Steps = steps;                  //Increase to get Smooth Circle
    float Pi=3.1416f;                   //PI
    glPushMatrix();
    glTranslatef(X, Y, 0);              //Move Circle Along Axes
    glPointSize(PointSize);             //Point Size
    glBegin(GL_POINTS);
    glColor3ub(ColorCode,ColorCode,ColorCode);  // Color

    for(int i=0;i<Steps;i++)
        {
            float A=(i*2*Pi)/Steps;
            float x = Radius * cos(A);
            float y = Radius * sin(A);
            glVertex2f(x,y);
        }
    glEnd();
    glPopMatrix();
}
///Circle One Third///
void CircleOneThird(float radius,int steps,int LessSteps,float X,float Y,float RotationAngle)
{
    float Radius = radius;              //Circle's Radius
    int Steps = steps;                  //Increase to get Smooth Circle
    float Pi=3.1416f;                   //PI
    glPushMatrix();
    glTranslatef(X, Y, 0);              //Move Circle Along Axes
    glRotatef(RotationAngle,0,0,1);     //Rotation Angle
    glBegin(GL_POINTS);
    for(int i=0;i<LessSteps;i++)
        {
            float A=(i*2*Pi)/Steps;
            float x = Radius * cos(A);
            float y = Radius * sin(A);
            glVertex2f(x,y);
        }
    glEnd();
    glPopMatrix();
}
///Circle One Third Fill///
void CircleOneThirdFill(float radius,int steps,int LessSteps,float X,float Y,float RotationAngle)
{
    float Radius = radius;              //Circle's Radius
    int Steps = steps;                  //Increase to get Smooth Circle
    float Pi=3.1416f;                   //PI
    glPushMatrix();
    glTranslatef(X, Y, 0);              //Move Circle Along Axes
    glRotatef(RotationAngle,0,0,1);     //Rotation Angle
    glBegin(GL_POLYGON);
    for(int i=0;i<LessSteps;i++)
        {
            float A=(i*2*Pi)/Steps;
            float x = Radius * cos(A);
            float y = Radius * sin(A);
            glVertex2f(x,y);
        }
    glEnd();
    glPopMatrix();
}
///TEXT Function


void renderBitmapString(float x,float y,float z,void *font,char*string)
{

char *c;
glRasterPos3f(x, y,z);

for(c=string; *c != '\0'; c++)
{
glutBitmapCharacter(font, *c);
}
}

/// Sound Funtion///


void AfterLauncesound()
{
    if (!isSound)
    {
        isSound=true;

            //PlaySound("a.wav", NULL, SND_ASYNC|SND_FILENAME);
    PlaySound("solid.wav", NULL,SND_ASYNC|SND_FILENAME|SND_LOOP);
    }


}

void Groundsound()
{
    if (!isSound)

    {
                isSound=true;
            //PlaySound("a.wav", NULL, SND_ASYNC|SND_FILENAME);
    PlaySound("powerup.wav", NULL,SND_ASYNC|SND_FILENAME|SND_LOOP);
    //PlaySound("cras.wav", NULL,SND_ASYNC|SND_FILENAME|SND_LOOP);
    }


}

void AfterCrashsound()
{
    if (isSound)
    {

            if (isRocketCrashed)

    {
                isSound=true;

            PlaySound("cras.wav", NULL,SND_ASYNC|SND_FILENAME|SND_LOOP);

    }


    }




}




// Design For Elements //
///Sky///
void Sky()
{
glBegin(GL_QUADS);        //1st Sky
glColor3ub(175, 207, 250);
glVertex2f(-50,-15);
glVertex2f(-50,30);
glVertex2f(50,30);
glVertex2f(50,-15);
glEnd();

glBegin(GL_QUADS);        //2nd Sky
glColor3ub(175, 207, 250);
glVertex2f(-50,30);
glColor3ub(0,0,0);
glVertex2f(-50,120);
glColor3ub(0,0,0);
glVertex2f(50,120);
glColor3ub(175, 207, 250);
glVertex2f(50,30);
glEnd();

glBegin(GL_QUADS);        //3rd Sky
glColor3ub(0,0,0);
glVertex2f(-50,120);
glVertex2f(-50,210);
glVertex2f(50,210);
glVertex2f(50,120);
glEnd();
}
//----------------------------Sky End
///Road//
void Road()
{
glBegin(GL_POLYGON);
glColor3ub(105, 105, 105); //Color
glVertex2f(-50,-15);
glVertex2f(-50,-28);
glVertex2f(50,-28);
glVertex2f(50,-15);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(188 ,143 ,143	); //Color
glVertex2f(-50,-28);
glVertex2f(50,-28);
glVertex2f(50,-30);
glVertex2f(-50,-30);
glEnd();
}
//----------------------------Road End

///Road Lines///
void RoadLines()
{
glLineWidth(1.5);
glBegin(GL_LINES);           //Road lines
glColor3f(1.0f, 1.0f, 1.0f); //Color

glVertex2f(-50,-21);
glVertex2f(-45,-21);

glVertex2f(-40,-21);
glVertex2f(-35,-21);


glVertex2f(-30,-21);
glVertex2f(-25,-21);

glVertex2f(-20,-21);
glVertex2f(-15,-21);

glVertex2f(-10,-21);
glVertex2f(-5, -21);

glVertex2f(0,-21);
glVertex2f(5,-21);

glVertex2f(10,-21);
glVertex2f(15,-21);

glVertex2f(20,-21);
glVertex2f(25,-21);

glVertex2f(30,-21);
glVertex2f(35,-21);

glVertex2f(40,-21);
glVertex2f(45,-21);
glEnd();
}
//----------------------------Road Lines End
///Rocket///
void RocketLaunchSmoke();
void Rocket(){
glLineWidth(5); //Width
glPushMatrix();
glTranslatef(RocketPosition,RocketPositionY,0);
glRotatef(RocketAngle,0,0,1);
glScalef(RocketSize,RocketSize,0);

if(isStartRocketSmoke){RocketLaunchSmoke();}

glBegin(GL_QUADS); //Middle
glColor3ub (233,37,37);// red
glVertex2f(-3,5);
glVertex2f(3,5);
glVertex2f(3,-5);
glVertex2f(-3,-5);
glEnd();

glBegin(GL_TRIANGLES); //Up Face
glColor3ub (233,37,37);
glVertex2f(-3,5);
glVertex2f(0,8);
glVertex2f(3,5);
glEnd();

glBegin(GL_POLYGON); //Lower Face
glColor3ub(255,255,255);//white
glVertex2f(2,-5);
glVertex2f(-2,-5);
glVertex2f(0,-6);
glEnd();

glBegin(GL_POLYGON); //Right 1st PolyGone
glColor3ub(255,255,255);
glVertex2f(3,1);
glVertex2f(4,0);
glVertex2f(4,-4.5f);
glVertex2f(3,-4.5f);
glEnd();

glBegin(GL_POLYGON); //Left 1st PolyGone
glColor3ub(255,255,255);
glVertex2f(-3,1);
glVertex2f(-4,0);
glVertex2f(-4,-4.5f);
glVertex2f(-3,-4.5f);
glEnd();

glBegin(GL_POLYGON); //Left 2nd PolyGone
glColor3ub (233,37,37);
glVertex2f(-4,-4.5f);
glVertex2f(-5,-6.5f);
glVertex2f(-6,-4.5f);
glVertex2f(-6,-2);
glVertex2f(-5,-1.5f);
glVertex2f(-4,-2);
glEnd();

glBegin(GL_POLYGON); //Right 2nd PolyGone
glVertex2f(4,-4.5f);
glVertex2f(5,-6.5f);
glVertex2f(6,-4.5f);
glVertex2f(6,-2);
glVertex2f(5,-1.5f);
glVertex2f(4,-2);
glEnd();

//-------------Windows
Circle(1.55f,15,0,2.5f,0,0,0,255);
glPointSize(5);
if(isRocketinGalaxy){
glColor3ub(26, 158, 235);
CircleOneThird(1.2f,50,30,0,2.5f,RocketWindowAngle);
glColor3ub(26, 158, 235);
CircleOneThird(0.65f,30,25,0,2.5f,RocketWindowAngle+95);
}
else{
glColor3ub(186, 11, 49);
CircleOneThird(1.2f,50,30,0,2.5f,RocketWindowAngle);
glColor3ub(186, 11, 49);
CircleOneThird(0.65f,30,25,0,2.5f,RocketWindowAngle+95);
}

glBegin(GL_LINES);
glColor4ub(0,0,0,100); //Middle
glVertex2f(-3,5);
glVertex2f(3,5);
glVertex2f(3,5);
glVertex2f(3,-5);
glVertex2f(3,-5);
glVertex2f(-3,-5);
glVertex2f(-3,-5);
glVertex2f(-3,5);


glVertex2f(-3,5);  //Up Face
glVertex2f(0,8);
glVertex2f(0,8);
glVertex2f(3,5);
glVertex2f(3,5);
glVertex2f(-3,5);

glVertex2f(2,-5);  //Lower Face
glVertex2f(-2,-5);
glVertex2f(-2,-5);
glVertex2f(0,-6);
glVertex2f(0,-6);
glVertex2f(2,-5);

glVertex2f(3,1); //Right 1st PolyGone
glVertex2f(4,0);
glVertex2f(4,0);
glVertex2f(4,-4.5f);
glVertex2f(4,-4.5f);
glVertex2f(3,-4.5f);

glVertex2f(-3,1); //Left 1st PolyGone
glVertex2f(-4,0);
glVertex2f(-4,0);
glVertex2f(-4,-4.5f);
glVertex2f(-4,-4.5f);
glVertex2f(-3,-4.5f);

glVertex2f(-4,-4.5f); //Left 2nd PolyGone
glVertex2f(-5,-6.5f);
glVertex2f(-5,-6.5f);
glVertex2f(-6,-4.5f);
glVertex2f(-6,-4.5f);
glVertex2f(-6,-2);
glVertex2f(-6,-2);
glVertex2f(-5,-1.5f);
glVertex2f(-5,-1.5f);
glVertex2f(-4,-2);

glVertex2f(4,-4.5f); //Right 2nd PolyGone
glVertex2f(5,-6.5f);
glVertex2f(5,-6.5f);
glVertex2f(6,-4.5f);
glVertex2f(6,-4.5f);
glVertex2f(6,-2);
glVertex2f(6,-2);
glVertex2f(5,-1.5f);
glVertex2f(5,-1.5f);
glVertex2f(4,-2);

glVertex2f(1.125,-3); //Lower Quad Sign
glVertex2f(-1.125,-3);
glVertex2f(1,-5);
glVertex2f(1,-3);
glVertex2f(-1,-5);
glVertex2f(-1,-3);

glColor3ub(255,255,255);
glVertex2f(1.5,0); //1st Mid Line
glVertex2f(-1.5,0);
glVertex2f(1.5,-1); //2nd Mid Line
glVertex2f(-1.5,-1);
glEnd();

glBegin(GL_QUADS); //Middle Shade
glColor4ub (0,0,0,100);
glVertex2f(-3,5);
glColor4ub (80,80,80,100);
glVertex2f(3,5);
glColor4ub (0,0,0,100);
glVertex2f(3,-5);
glColor4ub (25,25,25,100);
glVertex2f(-3,-5);
glEnd();

glBegin(GL_POLYGON); //Left 2nd PolyGone Shade
glColor4ub (0,0,0,150);
glVertex2f(-4,-4.5f);
glVertex2f(-5,-6.5f);
glColor4ub (50,50,50,150);
glVertex2f(-6,-4.5f);
glVertex2f(-6,-2);
glColor4ub (-50,50,50,150);
glVertex2f(-5,-1.5f);
glColor4ub (0,0,0,150);
glVertex2f(-4,-2);
glEnd();

glBegin(GL_POLYGON); //Right 2nd PolyGone Shade
glColor4ub (0,0,0,100);
glVertex2f(4,-4.5f);
glVertex2f(5,-6.5f);
glColor4ub (95,95,95,100);
glVertex2f(6,-4.5f);
glVertex2f(6,-2);
glColor4ub (50,50,50,100);
glVertex2f(5,-1.5f);
glColor4ub (85,85,85,100);
glVertex2f(4,-2);
glEnd();

glBegin(GL_TRIANGLES); //Up Face Shade
glColor4ub (0,0,0,100);
glVertex2f(-3,5);
glColor4ub (155,155,155,100);
glVertex2f(0,8);
glColor4ub (55,55,55,100);
glVertex2f(3,5);
glEnd();

glPopMatrix();
}
//--------------------Rocket End


///RocketHolder///
void RocketHolder(){
glLineWidth(5);
glBegin(GL_LINES);
glColor3ub(0,0,0);
glVertex2f(4,-13); //Left Line
glVertex2f(4,11);
glVertex2f(11,-13); //Right Line
glVertex2f(11,11);
glVertex2f(7.5,-13); //Mid Line
glVertex2f(7.5,11);
glVertex2f(3.9,11); //Up Line
glVertex2f(11.15,11);

glVertex2f(4,11); //Zig Zag Left 1
glVertex2f(11,7);
glVertex2f(4,7); //Zig Zag Left 2
glVertex2f(11,3);
glVertex2f(4,3); //Zig Zag Left 3
glVertex2f(11,-1);
glVertex2f(4,-1); //Zig Zag Left 4
glVertex2f(11,-5);
glVertex2f(4,-5); //Zig Zag Left 5
glVertex2f(11,-9);
glVertex2f(4,-9); //Zig Zag Left 6
glVertex2f(11,-13);

glVertex2f(4,7); //Zig Zag Left 1
glVertex2f(11,11);
glVertex2f(4,3); //Zig Zag Left 2
glVertex2f(11,7);
glVertex2f(4,-1); //Zig Zag Left 3
glVertex2f(11,3);
glVertex2f(4,-5); //Zig Zag Left 4
glVertex2f(11,-1);
glVertex2f(4,-9); //Zig Zag Left 5
glVertex2f(11,-5);
glVertex2f(4,-13); //Zig Zag Left 6
glVertex2f(11,-9);

glEnd();

glBegin(GL_QUADS); //Bottom Stand
glColor3ub(173, 94, 91);
glVertex2f(-1,-13);
glVertex2f(-1,-15);
glVertex2f(12.5,-15);
glVertex2f(12.5,-13);
glEnd();

glBegin(GL_QUADS); //Mid Stand
glColor3ub(173, 94, 91);
glVertex2f(6,-13);
glVertex2f(9,-13);
glVertex2f(9,1);
glVertex2f(6,1);
glEnd();

glBegin(GL_QUADS); //Top Stand
glColor3ub(173, 94, 91);
glVertex2f(1,1);
glVertex2f(9,1);
glVertex2f(9,4);
glVertex2f(1,4);
glEnd();

glBegin(GL_QUADS); //Mid Stand Shade
glColor3ub(61, 55, 55);
glVertex2f(9,-13);
glVertex2f(8,-13);
glVertex2f(8,4);
glVertex2f(9,4);
glEnd();

glEnd();

}
///Cloud///



void Cloud()
{
glPushMatrix();
glTranslatef(-30,35,0);
glScalef(0.5 + CloudSize,0.5 + CloudSize,0);
Circle(5,30,8,0,150,150,150,255);
Circle(5,30,9,-1,255);
Circle(6,30,-2,-8,255);
Circle(6,30,0.85,-0.65,150,150,150,255);
Circle(6,30,0,0,255);
Circle(8,35,-9,0.5,150,150,150,255);
Circle(8,35,-8,2,255);
glPopMatrix();


glPushMatrix();
glTranslatef(35,35,0);
glScalef(0.5 + CloudSize,0.5 + CloudSize,0);
Circle(5,30,8,0,150,150,150,255);
Circle(5,30,9,-1,219, 215, 215,255);
//Circle(6,30,-2,-8,255);
Circle(6,30,0.85,-0.65,150,150,150,255);
Circle(6,30,0,0,219, 215, 215,255);
Circle(8,35,-9,0.5,150,150,150,255);
Circle(8,35,-8,2,219, 215, 215,255);
glPopMatrix();



glPushMatrix();
glTranslatef(35,65,0);
glScalef(1.5 - CloudSize,1.5 - CloudSize,0);
Circle(6,20,-2,-8,255);
Circle(8,30,2,5,255);
Circle(6,20,0,0,255);
Circle(10,40,-12,0.5,150,150,150,255);
Circle(10,40,-11,2,255);
Circle(10,40,8,0,150,150,150,255);
Circle(10,40,9,-1,255);
glPopMatrix();



glPushMatrix();
glTranslatef(-35,60,0);
glScalef(1.5 - CloudSize,1.5 - CloudSize,0);
Circle(6,20,-2,-8,255);
Circle(8,30,2,5,255);
Circle(6,20,0,0,255);
Circle(10,40,-12,0.5,150,150,150,255);
Circle(10,40,-11,2,219, 215, 215,255);
Circle(10,40,8,0,150,150,150,255);
Circle(10,40,9,-1,219, 215, 215,255);
glPopMatrix();



glPushMatrix();
glTranslatef(35,80,0);
glScalef(1.5 - CloudSize,1.5 - CloudSize,0);
Circle(6,20,-2,-8,255);
Circle(8,30,2,5,255);
Circle(6,20,0,0,255);
Circle(10,40,-12,0.5,150,150,150,255);
Circle(10,40,-11,2,219, 215, 215,255);
Circle(10,40,8,0,150,150,150,255);
Circle(10,40,9,-1,219, 215, 215,255);
glPopMatrix();



glPushMatrix();
glTranslatef(-25,85,0);
glScalef(1.85 - CloudSize,1.85 - CloudSize,0);
glRotatef(180,0,0,1);
Circle(5,30,8,0,150,150,150,200);
Circle(5,30,9,-1,255);
Circle(8,30,-2,-7,255);
Circle(6,30,0.85,-0.65,150,150,150,200);
Circle(6,30,0,0,219, 215, 215,255);
Circle(8,35,-9,0.5,150,150,150,200);
Circle(8,35,-8,2,219, 215, 215,255);
glPopMatrix();


glPushMatrix();
glTranslatef(-10,110,0);
glScalef(1.85 - CloudSize,1.85 - CloudSize,0);
glRotatef(180,0,0,1);
Circle(5,30,8,0,150,150,150,200);
Circle(5,30,9,-1,255);
Circle(8,30,-2,-7,255);
Circle(6,30,0.85,-0.65,150,150,150,200);
Circle(6,30,0,0,219, 215, 215,255);
Circle(8,35,-9,0.5,150,150,150,200);
Circle(8,35,-8,2,219, 215, 215,255);
glPopMatrix();


}


void earthEnd(){

glPushMatrix();


glBegin(GL_QUADS);
glColor3ub(185, 237, 200);
glVertex2f(50,128);
glVertex2f(50,130);
glVertex2f(-50,130);
glVertex2f(-50,128);
glEnd();

glBegin(GL_LINES);
glColor3ub(33, 209, 84);
glVertex2f(-50, 129);
glVertex2f(50, 129);

glPopMatrix();


}
///Stars///

void Stars(){
glPushMatrix();
glRotatef(StarsAngel,0,0,1);
glScalef(1.5,1.5,0);
glPushMatrix();
glTranslatef(StarsPosition,125,0);
CirclePoints(30,20,0,0,5,255);
CirclePoints(20,10,0,0,5,255);
CirclePoints(10,5,0,0,5,255);
CirclePoints(5,5,0,0,5,255);
glPopMatrix();
glPushMatrix();
glTranslatef(StarsPosition+65,125,0);
CirclePoints(30,20,0,0,5,255);
CirclePoints(20,10,0,0,5,255);
CirclePoints(10,5,0,0,5,255);
CirclePoints(5,5,0,0,5,255);
glPopMatrix();
glPopMatrix();
}

///Trees///
void Tree()
{
    glBegin(GL_POLYGON);
    glColor3ub(10, 135, 31);
    glVertex2f(-38,0);
    glVertex2f(-45,-12);
    glVertex2f(-32,-12);
    glEnd();

//2
    glBegin(GL_POLYGON);
    glColor3ub(90,32,8);
    glVertex2f(-40,-12);
    glVertex2f(-40,-15);
    glVertex2f(-37,-15);
    glVertex2f(-37,-12);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(76,153,0);
    glVertex2f(-22,0);
    glVertex2f(-28,-11);
    glVertex2f(-17,-11);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(90,32,8);
    glVertex2f(-24,-11);
    glVertex2f(-24,-15);
    glVertex2f(-21,-15);
    glVertex2f(-21,-11);
    glEnd();

//3
    glBegin(GL_POLYGON);
    glColor3ub(102,204,0);
    glVertex2f(-29,6);
    glVertex2f(-36,-10);
    glVertex2f(-23,-10);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(90,32,8);
    glVertex2f(-31,-10);
    glVertex2f(-31,-15);
    glVertex2f(-28,-15);
    glVertex2f(-28,-10);
    glEnd();
//4
    glBegin(GL_POLYGON);
    glColor3ub(0,102,0);
    glVertex2f(45,1);
    glVertex2f(41,-10);
    glVertex2f(49,-10);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(90,32,8);
    glVertex2f(44,-10);
    glVertex2f(46,-10);
    glVertex2f(46,-15);
    glVertex2f(44,-15);
    glEnd();



//5
    glBegin(GL_POLYGON);
    glColor3ub(102,204,0);
    glVertex2f(41,-2);
    glVertex2f(37,-11);
    glVertex2f(45,-11);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(90,32,8);
    glVertex2f(40,-11);
    glVertex2f(42,-11);
    glVertex2f(42,-15);
    glVertex2f(40,-15);
    glEnd();

}
//-------------------Trees End




///Lorry///
void Lorry()
{

    glPushMatrix();
    glRotatef(LorryAngle,0,1,0);
    glTranslatef(LorryPosition,0,0);
    glPushMatrix();
    glTranslatef(40,0,0);
    glLineWidth(0.1);

//body

    glBegin(GL_POLYGON);
    glColor3ub(255,153,51);
    glVertex2f(-28,-14);
    glVertex2f(-10,-14);
    glVertex2f(-10,-22);
    glVertex2f(-28,-22);
    glEnd();

//Inner body

    glBegin(GL_POLYGON);
    glColor3ub(255,204,153);
    glVertex2f(-27,-14.6);
    glVertex2f(-11,-14.6);
    glVertex2f(-11,-19.5);
    glVertex2f(-27,-19.5);
    glEnd();


//front part

    glBegin(GL_POLYGON);
    glColor3ub(255,153,51);
    glVertex2f(-10,-17);
    glVertex2f(-10,-20);
    glVertex2f(-5,-20);
    glVertex2f(-7,-17);
    glEnd();

//window
    glBegin(GL_POLYGON);
    glColor3ub(102,178,255);
    glVertex2f(-9.5,-17.5);
    glVertex2f(-9.5,-19.5);
    glVertex2f(-5.8,-19.5);
    glVertex2f(-7.2,-17.5);
    glEnd();

//bottom front part

    glBegin(GL_POLYGON);
    glColor3ub(0,0,153);
    glVertex2f(-10,-20);
    glVertex2f(-5,-20);
    glVertex2f(-5,-22);
    glVertex2f(-10,-22);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(225,225,225);
    glVertex2f(-8,-20.2);
    glVertex2f(-9,-20.2);
    glVertex2f(-9,-20.4);
    glVertex2f(-8,-20.4);
    glEnd();


//Tires

    Circle(1.6f,20,-24, -22,0);
    Circle(0.8f,20,-24, -22,208);
    Circle(1.6f,20,-20.5, -22,0); //middle
    Circle(0.8f,20,-20.5, -22,208); //middle
    Circle(1.6f,20,-9, -22,0);
    Circle(0.8f,20,-9, -22,208);

    glPopMatrix();
    glPopMatrix();

}
//-----------------------------Lorry End







///Building//
void Building()

{

    ///3rd LAYER///------------------------------------------------------

glBegin(GL_POLYGON);
glColor3ub(137, 178, 232); //Color

glVertex2f( 29 , -15 );
glVertex2f( 29 , 28 );
glVertex2f( 11 , 28 );
glVertex2f( 11 , 15 );
glVertex2f( 6 , 15 );
glVertex2f( 6 ,-15 );
glEnd();





glBegin(GL_POLYGON);
glColor3ub(137, 178, 232); //Color

glVertex2f( -20, -15 );
glVertex2f( -20 , 28 );
glVertex2f( -31 , 28 );
glVertex2f( -31 , 3 );
glVertex2f( -32 , 3 );
glVertex2f( -32 , -15 );
glEnd();

//glEnd();

//////////////


///3rd layer 1st building window

glBegin(GL_POLYGON);
glColor3ub(195,214,238); //Color

glVertex2f( 27,19 );
glVertex2f( 27,25);
glVertex2f( 24,25);
glVertex2f( 24,19);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(195,214,238); //Color

glVertex2f( 22,19 );
glVertex2f( 22,25);
glVertex2f( 19,25);
glVertex2f( 19,19);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(195,214,238); //Color

glVertex2f( 17,19 );
glVertex2f( 17,25);
glVertex2f( 14,25);
glVertex2f( 14,19);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(195,214,238); //Color

glVertex2f( 22,6 );
glVertex2f( 22,12);
glVertex2f( 19,12);
glVertex2f( 19,6);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(195,214,238); //Color

glVertex2f( 17,6 );
glVertex2f( 17,12);
glVertex2f( 14,12);
glVertex2f( 14,6);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(120, 157, 204); //Color

glVertex2f( 11,15);
glVertex2f( 11,28);
glVertex2f( 8,25);
glVertex2f( 8,15);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(120, 157, 204); //Color

glVertex2f( 6,-15);
glVertex2f( 6,15);
glVertex2f( 3,12);
glVertex2f( 3,-15);
glEnd();



////////////////////////

///3rd layer 2nd building

glBegin(GL_POLYGON);
glColor3ub(87,133,194); //Color

glVertex2f( -22,- 10 );
glVertex2f( -22,27);
glVertex2f( -23,27);
glVertex2f( -23,-10);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(87,133,194); //Color

glVertex2f( -24,-10 );
glVertex2f( -24,27);
glVertex2f( -25,27);
glVertex2f( -25,-10);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(87,133,194); //Color

glVertex2f( -26,- 10 );
glVertex2f( -26,27);
glVertex2f( -27,27);
glVertex2f( -27,-10);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(87,133,194); //Color

glVertex2f( -28,- 10 );
glVertex2f( -28,27);
glVertex2f( -29,27);
glVertex2f( -29,-10);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(137, 166, 204); //Color

glVertex2f( -17,-15 );
glVertex2f( -17,25);
glVertex2f( -20,28);
glVertex2f( -20,-15);
glEnd();





    ///2ND LAYER///------------------------------------------------------

glBegin(GL_POLYGON);
glColor3ub(97, 144, 207); //Color

glVertex2f( 40 , -15 );
glVertex2f( 40 , 20 );
glVertex2f( 24 , 22 );
glVertex2f( 24 ,11 );
glVertex2f( 15 , 11 );
glVertex2f( 15 , -15 );
glEnd();

glBegin(GL_POLYGON);
glColor3ub(137, 178, 232); ///Color window
glVertex2f(-12,5);
glVertex2f(-12,10);
glVertex2f(-16,10);
glVertex2f(-16,5);
glEnd();


glBegin(GL_POLYGON);
glColor3ub(97, 144, 207); //Color

glVertex2f( 0, -15 );
glVertex2f( 0 ,9 );
glVertex2f( -2 , 9 );
glVertex2f( -2 , 24 );
glVertex2f( -19, 24 );
glVertex2f( -19 , -15 );
glEnd();

glBegin(GL_POLYGON);
glColor3ub(97, 144, 207); //Color

glVertex2f( -32, -15 );
glVertex2f( -32 , 8 );
glVertex2f( -43 , 8 );
glVertex2f( -43 , 27 );
glVertex2f( -50 , 27 );
glVertex2f( -50, -15 );
glEnd();

glBegin(GL_POLYGON);
glColor3ub(135, 176, 230); //Color

glVertex2f( 3,-15 );
glVertex2f( 3,6 );
glVertex2f( 0,9 );
glVertex2f( 0,-15 );

glEnd();
glBegin(GL_POLYGON);
glColor3ub(135, 176, 230); //Color

glVertex2f( 1,8 );
glVertex2f( 1,21 );
glVertex2f( -2,24 );
glVertex2f( -2,9 );
glVertex2f( 0,9 );

glEnd();


/// 2nd layer 1st Building///

glBegin(GL_POLYGON);
glColor3ub(137, 178, 232); //Color
glVertex2f(38,-15);
glVertex2f(38,18);
glVertex2f(26,20);
glVertex2f(26,-15);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(137, 178, 232); //Color
glVertex2f( 23,-15 );
glVertex2f( 23,9 );
glVertex2f( 17,9 );
glVertex2f( 17,-15 );
glEnd();


glBegin(GL_POLYGON);
glColor3ub(171,198,235); //Color

glVertex2f( 38,4 );
glVertex2f( 38,7 );
glVertex2f( 26,18 );
glVertex2f( 26,13 );


glEnd();



glLineWidth(4);
glBegin(GL_LINES);
glColor3ub(97, 144, 207);
glVertex2f( 32, -15 );
glVertex2f( 32,20 );
glEnd();

glLineWidth(2);
glBegin(GL_LINES);
glColor3ub(97, 144, 207);
glVertex2f( 26,16 );
glVertex2f( 38,16 );
glVertex2f( 38,12 );
glVertex2f( 26,12 );
glVertex2f( 26,8 );
glVertex2f( 38,8 );
glVertex2f( 38,4 );
glVertex2f( 26,4 );
glVertex2f( 26,0 );
glVertex2f( 38,0 );
glVertex2f( 38,-4 );
glVertex2f( 26,-4 );
glVertex2f( 26,-8 );
glVertex2f( 38,-8 );
glEnd();










glBegin(GL_POLYGON);
glColor3ub(95,129,173); //Color

glVertex2f( -3,-15);
glVertex2f( -3,-9 );
glVertex2f( -4,-9 );
glVertex2f( -4,-15 );
glEnd();

glBegin(GL_POLYGON);
glColor3ub(95,129,173); //Color

glVertex2f( -2,-9);
glVertex2f( -2,-8 );
glVertex2f( -11,-8 );
glVertex2f( -11,-9 );
glEnd();

glBegin(GL_POLYGON);
glColor3ub(137,178,232); //Color

glVertex2f( -4,-15);
glVertex2f( -4,-9 );
glVertex2f( -11,-9 );
glVertex2f( -11,-15 );
glEnd();



glBegin(GL_POLYGON);
glColor3ub(171,198,235); //Color

glVertex2f( -4,-14);
glVertex2f( -4,-13 );
glVertex2f( -8,-9 );
glVertex2f( -10,-9 );

glEnd();



//glLineWidth(50);
//glBegin(GL_LINES);
//glColor3ub(95,129,173); //Color
//glVertex2f( -11, -15 );
//glVertex2f( -11,-9 );
//
//glEnd();



glBegin(GL_POLYGON);
glColor3ub(95,129,173); //Color

glVertex2f( -10,-15);
glVertex2f( -10,-9 );
glVertex2f( -11,-9 );
glVertex2f( -11,-15 );
glEnd();





glLineWidth(10);
glBegin(GL_LINES);
glColor3ub(95,129,173); //Color
glVertex2f( -7, -15 );
glVertex2f( -7,-9 );

glEnd();







    ///1ST LAYER///----------------------------------------


glBegin(GL_POLYGON);
glColor3ub(60, 108, 171); //Color
glVertex2f( 5 ,4 );
glVertex2f( 22 , 4  );
glVertex2f( 22 , -15  );
glVertex2f( 5, -15   );
glEnd();


/*
glBegin(GL_POLYGON);
glColor3ub(60, 108, 171); //Color
glVertex2f( 50 , -15 );
glVertex2f( 50 , 10 );
glVertex2f(  36 , 10 );
glVertex2f( 36 , 0 );
glVertex2f( 34 , 0 );
glVertex2f( 34 , -10 );
glVertex2f( 31 , -10 );
glVertex2f( 31 , -15 );
glEnd();
*/




glBegin(GL_POLYGON);
glColor3ub(60, 108, 171); //Color
glVertex2f( 5 ,4 );
glVertex2f( 22 , 4  );
glVertex2f( 22 , -15  );
glVertex2f( 5, -15   );
glEnd();



glBegin(GL_POLYGON);
glColor3ub(60, 108, 171); //Color
glVertex2f( 50 , -15 );
glVertex2f( 50 , 10 );
glVertex2f(  36 , 10 );
glVertex2f(  36 , -15 );

glEnd();

glBegin(GL_POLYGON);
glColor3ub(60, 108, 171); //Color
glVertex2f(36,-2 );
glVertex2f( 36 , 0 );
glVertex2f(  32 , 0 );
glVertex2f(  32 , -2 );

glEnd();

glBegin(GL_POLYGON);
glColor3ub(60, 108, 171); //Color
glVertex2f( 34 , -15 );
glVertex2f( 34 , -2 );
glVertex2f(  33 , -2 );
glVertex2f(  33 , -15 );

glEnd();

glBegin(GL_POLYGON);
glColor3ub(60, 108, 171); //Color
glVertex2f( 36 , -15 );
glVertex2f( 36 , -10 );
glVertex2f(  35 , -10 );
glVertex2f(  34 , -12 );
glVertex2f(  34,-15 );
glEnd();



glBegin(GL_POLYGON);
glColor3ub(79, 140, 219); //Color

glVertex2f(36,0);
glVertex2f(36,10);
glVertex2f(34,8);
glVertex2f(34,0);
glEnd();





glBegin(GL_POLYGON);
glColor3ub(120, 157, 204); //Color
glVertex2f( 48,-15 );
glVertex2f( 48,-1 );
glVertex2f(  38,-1 );
glVertex2f(  38,-15 );
glEnd();

glBegin(GL_POLYGON);
glColor3ub(152, 189, 235); //Color
glVertex2f( 48,-15 );
glVertex2f( 48,-13 );
glVertex2f(  38,-6 );
glVertex2f(  38,-1 );
glEnd();

glBegin(GL_POLYGON);
glColor3ub(152, 189, 235); //Color
glVertex2f( 48,-9 );
glVertex2f( 48,-7 );
glVertex2f(  43,-1 );
glVertex2f(  40,-1 );
glEnd();






/*
glBegin(GL_POLYGON);
glColor3ub(60, 108, 171); //Color
glVertex2f( -8 , -15 );
glVertex2f(  -8 , -7 );
glVertex2f(  -11 , -7 );
glVertex2f(  -11 , -15 );


/*glVertex2f(  -11 , -15 );
glVertex2f( -11 , 1 );
glVertex2f( -13 , 1 );
glVertex2f( -13 , 10 );
glVertex2f( -27, -15 );
glVertex2f( -27 , -10 );
glVertex2f( -34 , -10 );
glVertex2f( -34 , -15 );
glEnd();
*/
glBegin(GL_POLYGON);
glColor3ub(60, 108, 171); //Color
glVertex2f(  -11 , -15 );
glVertex2f( -11 , 1 );
glVertex2f( -13 , 1 );
glVertex2f( -13 , 10 );
glVertex2f( -27 , 10 );
glVertex2f( -27 , -15 );

glEnd();

glBegin(GL_POLYGON);
glColor3ub(60, 108, 171); //Color
glVertex2f( -27, -15 );
glVertex2f( -27 , -10 );
glVertex2f( -34 , -10 );
glVertex2f( -34 , -15 );

glEnd();

glBegin(GL_POLYGON);
glColor3ub(60, 108, 171); //Color

glVertex2f( -34 , -15 );
glVertex2f( -34 , 21 );
glVertex2f( -48 , 21 );
glVertex2f( -48 , -15 );
glEnd();

glBegin(GL_POLYGON);
glColor3ub(60, 108, 171); //Color
glVertex2f( 24,11 );
glVertex2f( 24,22);
glVertex2f( 22,19);
glVertex2f( 22,11 );
glEnd();

glBegin(GL_POLYGON);
glColor3ub(60, 108, 171); //Color
glVertex2f( 15,-15 );
glVertex2f( 15,11);
glVertex2f( 13,8);
glVertex2f( 13,-15 );
glEnd();

glBegin(GL_POLYGON);
glColor3ub(75, 125, 191); //Color
glVertex2f( 21,-15 );
glVertex2f( 21,6);
glVertex2f( 7,6);
glVertex2f( 7,-15 );
glEnd();

glBegin(GL_POLYGON);
glColor3ub(60, 108, 171); //Color
glVertex2f( 17,-15 );
glVertex2f( 17,6);
glVertex2f( 7,6);
glVertex2f( 7,-15 );
glEnd();

glBegin(GL_POLYGON);
glColor3ub(75, 125, 191); //Color
glVertex2f( 22,6 );
glVertex2f( 22,7);
glVertex2f( 17,7);
glVertex2f( 17,6 );
glEnd();

glBegin(GL_POLYGON);
glColor3ub(60, 108, 171); //Color

glVertex2f( 17,7);
glVertex2f( 17,6 );
glVertex2f( 6,7 );
glVertex2f( 6,6);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(75, 125, 191); //Color

glVertex2f( 22,-15);
glVertex2f( 22,4);
glVertex2f( 18,4);
glVertex2f( 18,-15);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(60, 108, 171); //Color

glVertex2f( 18,-15);
glVertex2f( 18,4);
glVertex2f( 17,4);
glVertex2f( 17,-15);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(137, 178, 232); //Color

glVertex2f( 21,-15);
glVertex2f( 21,3);
glVertex2f( 19,3);
glVertex2f( 19,-15);
glEnd();




///1st layer 3rd Building///





glBegin(GL_POLYGON);
glColor3ub(60, 108, 171); //Color
glVertex2f( 5 ,4 );
glVertex2f( 22 , 4  );
glVertex2f( 22 , -15  );
glVertex2f( 5, -15   );
glEnd();

glLineWidth(3);
glBegin(GL_LINES);
glVertex2f( 36, -5 );
glVertex2f( 34,-2 );
glVertex2f( 34, -5 );
glVertex2f( 36, -2 );
glEnd();

glBegin(GL_POLYGON);
glColor3ub(60, 108, 171); //Color
glVertex2f( 50 , -15 );
glVertex2f( 50 , 10 );
glVertex2f(  36 , 10 );
glVertex2f(  36 , -15 );

glEnd();

glBegin(GL_POLYGON);
glColor3ub(60, 108, 171); //Color
glVertex2f(36,-2 );
glVertex2f( 36 , 0 );
glVertex2f(  32 , 0 );
glVertex2f(  32 , -2 );

glEnd();

glBegin(GL_POLYGON);
glColor3ub(60, 108, 171); //Color
glVertex2f( 34 , -15 );
glVertex2f( 34 , -2 );
glVertex2f(  33 , -2 );
glVertex2f(  33 , -15 );

glEnd();

glBegin(GL_POLYGON);
glColor3ub(60, 108, 171); //Color
glVertex2f( 36 , -15 );
glVertex2f( 36 , -10 );
glVertex2f(  35 , -10 );
glVertex2f(  34 , -12 );
glVertex2f(  34,-15 );
glEnd();

glBegin(GL_POLYGON);
glColor3ub(120, 157, 204); //Color
glVertex2f( 48,-15 );
glVertex2f( 48,-1 );
glVertex2f(  38,-1 );
glVertex2f(  38,-15 );
glEnd();

glBegin(GL_POLYGON);
glColor3ub(152, 189, 235); //Color
glVertex2f( 48,-15 );
glVertex2f( 48,-13 );
glVertex2f(  38,-6 );
glVertex2f(  38,-1 );
glEnd();


glBegin(GL_POLYGON);
glColor3ub(152, 189, 235); //Color
glVertex2f( 48,-9 );
glVertex2f( 48,-7 );
glVertex2f(  43,-1 );
glVertex2f(  40,-1 );
glEnd();



/*glBegin(GL_POLYGON);
glColor3ub(60, 108, 171); //Color
glVertex2f( -8 , -15 );
glVertex2f(  -8 , -7 );
glVertex2f(  -11 , -7 );
glVertex2f(  -11 , -15 );
/*glVertex2f(  -11 , -15 );
glVertex2f( -11 , 1 );
glVertex2f( -13 , 1 );
glVertex2f( -13 , 10 );
glVertex2f( -27, -15 );
glVertex2f( -27 , -10 );
glVertex2f( -34 , -10 );
glVertex2f( -34 , -15 );
;*/
/*glEnd();

glBegin(GL_POLYGON);
glColor3ub(60, 108, 171); //Color
glVertex2f(  -11 , -15 );
glVertex2f( -11 , 1 );
glVertex2f( -13 , 1 );
glVertex2f( -13 , 10 );
glVertex2f( -27 , 10 );
glVertex2f( -27 , -15 );

glEnd();*/

glBegin(GL_POLYGON);
glColor3ub(60, 108, 171); //Color
glVertex2f( -13,-15 );
glVertex2f( -13 ,10);
glVertex2f( -14 , 10 );
glVertex2f( -14,11 );
glVertex2f( -26,11 );
glVertex2f( -26,10 );
glVertex2f( -27,10 );
glVertex2f( -27,-15 );

glEnd();

glBegin(GL_POLYGON);
glColor3ub(117, 168, 235); //Color
glVertex2f( -15, -10 );
glVertex2f( -15 , -6 );
glVertex2f( -18,-6 );
glVertex2f( -18,-10 );

glEnd();

glBegin(GL_POLYGON);
glColor3ub(117, 168, 235); //Color
glVertex2f( -15, -3 );
glVertex2f( -15 , 1 );
glVertex2f( -18,1 );
glVertex2f( -18,-3 );

glEnd();

glBegin(GL_POLYGON);
glColor3ub(117, 168, 235); //Color
glVertex2f( -15, 4);
glVertex2f( -15 , 8 );
glVertex2f( -18,8);
glVertex2f( -18,4 );

glEnd();

glBegin(GL_POLYGON);
glColor3ub(117, 168, 235); //Color
glVertex2f( -22, 4 );
glVertex2f( -22,8 );
glVertex2f( -25,8 );
glVertex2f( -25,4 );

glEnd();

glBegin(GL_POLYGON);
glColor3ub(117, 168, 235); //Color
glVertex2f( -22, -3 );
glVertex2f( -22,1 );
glVertex2f( -25,1 );
glVertex2f( -25,-3 );

glEnd();

glBegin(GL_POLYGON);
glColor3ub(117, 168, 235); //Color
glVertex2f( -22, -10 );
glVertex2f( -22,-6 );
glVertex2f( -25,-6);
glVertex2f( -25,-10 );

glEnd();

/*glBegin(GL_POLYGON);
glColor3ub(84, 128, 186); //Color
glVertex2f( -11, -15 );
glVertex2f( -11,8 );
glVertex2f( -13,10 );
glVertex2f( -13,-15 );

glEnd();
*/

glBegin(GL_POLYGON);
glColor3ub(60, 108, 171); //Color
glVertex2f( -27, -15 );
glVertex2f( -27 , -10 );
glVertex2f( -34 , -10 );
glVertex2f( -34 , -15 );

glEnd();

glBegin(GL_POLYGON);
glColor3ub(60, 108, 171); //Color

glVertex2f( -34 , -15 );
glVertex2f( -34 , 21 );
glVertex2f( -48 , 21 );
glVertex2f( -48 , -15 );
glEnd();

glBegin(GL_POLYGON);
glColor3ub(60, 108, 171); //Color
glVertex2f( 24,11 );
glVertex2f( 24,22);
glVertex2f( 22,19);
glVertex2f( 22,11 );
glEnd();

glBegin(GL_POLYGON);
glColor3ub(60, 108, 171); //Color
glVertex2f( 15,-15 );
glVertex2f( 15,11);
glVertex2f( 13,8);
glVertex2f( 13,-15 );
glEnd();

glBegin(GL_POLYGON);
glColor3ub(75, 125, 191); //Color
glVertex2f( 21,-15 );
glVertex2f( 21,6);
glVertex2f( 7,6);
glVertex2f( 7,-15 );
glEnd();

glBegin(GL_POLYGON);
glColor3ub(60, 108, 171); //Color
glVertex2f( 17,-15 );
glVertex2f( 17,6);
glVertex2f( 7,6);
glVertex2f( 7,-15 );
glEnd();

glBegin(GL_POLYGON);
glColor3ub(75, 125, 191); //Color
glVertex2f( 22,6 );
glVertex2f( 22,7);
glVertex2f( 17,7);
glVertex2f( 17,6 );
glEnd();

glBegin(GL_POLYGON);
glColor3ub(60, 108, 171); //Color

glVertex2f( 17,7);
glVertex2f( 17,6 );
glVertex2f( 6,7 );
glVertex2f( 6,6);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(75, 125, 191); //Color

glVertex2f( 22,-15);
glVertex2f( 22,4);
glVertex2f( 18,4);
glVertex2f( 18,-15);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(60, 108, 171); //Color

glVertex2f( 18,-15);
glVertex2f( 18,4);
glVertex2f( 17,4);
glVertex2f( 17,-15);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(137, 178, 232); //Color

glVertex2f( 21,-15);
glVertex2f( 21,3);
glVertex2f( 19,3);
glVertex2f( 19,-15);
glEnd();






}
//----------------------------Building End

///Windows///------------------------------------------------------
void BuildingWindows()
{
/*glBegin(GL_POLYGON);
glColor3ub(137, 178, 232); //Color
glVertex2f(30,14);
glVertex2f(30,19);
glVertex2f(26,19);
glVertex2f(26,14);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(137, 178, 232); //Color
glVertex2f(37,14);
glVertex2f(37,19);
glVertex2f(33,19);
glVertex2f(33,14);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(137, 178, 232); //Color
glVertex2f(30,5);
glVertex2f(30,10);
glVertex2f(26,10);
glVertex2f(26,5);
glEnd();
*/
glBegin(GL_POLYGON);
glColor3ub(137, 178, 232); ///Color window
glVertex2f(-4,15);
glVertex2f(-4,20);
glVertex2f(-7,20);
glVertex2f(-7,15);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(137, 178, 232); ///Color window
glVertex2f(-9,15);
glVertex2f(-9,20);
glVertex2f(-12,20);
glVertex2f(-12,15);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(137, 178, 232); ///Color window
glVertex2f(-14,15);
glVertex2f(-14,20);
glVertex2f(-17,20);
glVertex2f(-17,15);
glEnd();

///2nd layer 2nd building

glBegin(GL_POLYGON);
glColor3ub(137, 178, 232); ///Color window
glVertex2f(-4, 5);
glVertex2f(-4,10);
glVertex2f(-7,10);
glVertex2f(-7,5);

glEnd();

glBegin(GL_POLYGON);
glColor3ub(137, 178, 232); ///Color window
glVertex2f(-9, 5);
glVertex2f(-9,10);
glVertex2f(-12,10);
glVertex2f(-12,5);

glEnd();

glBegin(GL_POLYGON);
glColor3ub(137, 178, 232); ///Color window
glVertex2f(-4, -5);
glVertex2f(-4,0);
glVertex2f(-7,0);
glVertex2f(-7,-5);

glEnd();

glBegin(GL_POLYGON);
glColor3ub(137, 178, 232); ///Color window
glVertex2f(-9, -5);
glVertex2f(-9,0);
glVertex2f(-11,0);
glVertex2f(-11,-5);

glEnd();

///1st layer 4th building

glBegin(GL_POLYGON);
glColor3ub(137, 178, 232); ///Color window
glVertex2f(-37, -4);
glVertex2f(-37,17);
glVertex2f(-40,17);
glVertex2f(-40,-4);

glEnd();

glBegin(GL_POLYGON);
glColor3ub(137, 178, 232); ///Color window
glVertex2f(-42, -4);
glVertex2f(-42,17);
glVertex2f(-45,17);
glVertex2f(-45,-4);

glEnd();
glBegin(GL_POLYGON);
glColor3ub(137, 178, 232); ///Color window
glVertex2f(-37, -15);
glVertex2f( -37,-9);
glVertex2f(-45 ,-9 );
glVertex2f(-45,-15);

glEnd();

///glitch

//glEnd();
glBegin(GL_POLYGON);
glColor3ub(87, 133, 194); ///Color window
glVertex2f(-31, -10);
glVertex2f( -31,19);
glVertex2f(-34 ,21 );
glVertex2f(-34,-10);

glEnd();


///1st layer 2nd building

glBegin(GL_POLYGON);
glColor3ub(87, 133, 194); //Color

glVertex2f( 15,-15);
glVertex2f( 15,-10);
glVertex2f( 9,-10);
glVertex2f( 9,-15);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(137, 178, 232); //Color

glVertex2f( 14,-15);
glVertex2f( 14,-11);
glVertex2f( 10,-11);
glVertex2f( 10,-15);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(137, 178, 232); //Color

glVertex2f(16,3 );
glVertex2f( 16,4);
glVertex2f( 8,4);
glVertex2f( 8,3);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(137, 178, 232); //Color

glVertex2f(16,1 );
glVertex2f( 16,2);
glVertex2f( 8,2);
glVertex2f( 8,1);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(137, 178, 232); //Color

glVertex2f( 16,-1);
glVertex2f( 16,0);
glVertex2f( 8,0);
glVertex2f(8,-1 );
glEnd();

glBegin(GL_POLYGON);
glColor3ub(137, 178, 232); //Color

glVertex2f(16,-3 );
glVertex2f(16,-2 );
glVertex2f( 8,-2);
glVertex2f( 8,-3);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(137, 178, 232); //Color

glVertex2f( 16,-5);
glVertex2f( 16,-4 );
glVertex2f( 8,-4);
glVertex2f( 8,-5);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(137, 178, 232); //Color

glVertex2f( 16,-7 );
glVertex2f( 16,-6);
glVertex2f( 8,-6);
glVertex2f( 8,-7);
glEnd();


///1st layer 3rd Building///


glBegin(GL_POLYGON);
glColor3ub(84, 128, 186); //Color
glVertex2f( -11, -15 );
glVertex2f( -11,8 );
glVertex2f( -13,10 );
glVertex2f( -13,-15 );

glEnd();




///reflection
glBegin(GL_POLYGON);
glColor3ub(171, 198, 235); ///Color window
glVertex2f(-37, 5);
glVertex2f(-37,9);
glVertex2f(-40,13);
glVertex2f(-40,9);

glEnd();

glBegin(GL_POLYGON);
glColor3ub(171, 198, 235); ///Color window
glVertex2f(-42, 4);
glVertex2f(-42,8);
glVertex2f(-45,13);
glVertex2f(-45,8);

glEnd();


/*glBegin(GL_POLYGON);
glColor3ub(137, 178, 232); ///Color window
glVertex2f(-5,5);
glVertex2f(-5,10);
glVertex2f(-9,10);
glVertex2f(-9,5);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(137, 178, 232); ///Color window
glVertex2f(-5,15);
glVertex2f(-5,20);
glVertex2f(-9,20);
glVertex2f(-9,15);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(137, 178, 232); ///Color window
glVertex2f(-12,15);
glVertex2f(-12,20);
glVertex2f(-16,20);
glVertex2f(-16,15);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(137, 178, 232); ///Color window
glVertex2f(-5,-5);
glVertex2f(-5,0);
glVertex2f(-9,0);
glVertex2f(-9,-5);
glEnd();


/*glBegin(GL_POLYGON);
glColor3ub(137, 178, 232); ///Color window
glVertex2f(-12,5);
glVertex2f(-12,10);
glVertex2f(-16,10);
glVertex2f(-16,5);
glEnd();
*/

/*glBegin(GL_POLYGON);
glColor3ub(105, 105, 105); //Color
glVertex2f(37,5);
glVertex2f(37,10);
glVertex2f(33,10);
glVertex2f(33,5);
glEnd();
*/
}
//----------------------------Windows End





















/// Nasa Circle in Building///
void Nasa()
{
    glColor3ub(150,0,0);
glPushMatrix();
glTranslatef(39.9,7,0);
glRotatef(NasaCircleAngle*5,0,0,1);
glPointSize(7.5);
CircleOneThird(2.15,60,30,0,0,0);
glPopMatrix();

Circle(2,30,40, 7,20, 95, 160,150); //NASA Logo Circle
CirclePoints(1.85,7,40, 7,1.5,255); //Circle Points
CirclePoints(1.5,7,40, 7,3,255); //Circle Points
CirclePoints(1,5,40, 7,3,255); //Circle Points
CirclePoints(0.5,3,40, 7,3,255); //Circle Points
glColor3f(0.0,0.0,0.0);
renderBitmapString(36,3,0,GLUT_BITMAP_HELVETICA_18," AIUB SPACE CENTER ");


glPopMatrix();
}


///Cars///

void Car()
{
glPushMatrix();
glRotatef(CarAngle,0,1,0);
glTranslatef(CarPosition,0,0);
glPushMatrix();
glTranslatef(40,0,0);
glLineWidth(0.1);

glBegin(GL_QUADS); // upper part
glColor3ub(217, 237, 66);
glVertex2f(-49,-18);
glVertex2f(-34.1,-18);
glVertex2f(-38, -16);
glVertex2f(-45, -16);
glEnd();

glBegin(GL_QUADS); // window
glColor3ub(163, 147, 149);


glVertex2f(-48,-17.8);
glVertex2f(-34.6,-17.8);
glVertex2f(-38, -16.2);
glVertex2f(-45, -16.2);

glEnd();

glBegin(GL_QUADS);   // lower part
glColor3ub(217, 237, 66);

glVertex2f(-49,-18);
glVertex2f(-48.5,-20);
glVertex2f(-34,-20);
glVertex2f(-34,-18);
glEnd();


glBegin(GL_QUADS); // front part
glColor3ub(46, 34, 36);

glVertex2f(-34,-18);
glVertex2f(-33,-18.5);
glVertex2f(-33,-20);
glVertex2f(-34,-20);
glEnd();

glBegin(GL_QUADS);   // lower small part
glColor3ub(107, 227, 121);

glVertex2f(-48.5,-20);
glVertex2f(-47,-20.5);
glVertex2f(-35,-20.5);
glVertex2f(-33,-20);

glEnd();

glBegin(GL_LINES);
glColor3ub(74, 74, 74);
glVertex2f(-38, -16);
glVertex2f(-38, -20);

glEnd();

glBegin(GL_LINES);
glColor3ub(74, 74, 74);
glVertex2f(-40, -16.2);
glVertex2f(-40, -20);

glEnd();


glBegin(GL_LINES);
glColor3ub(74, 74, 74);
glVertex2f(-43, -16.2);
glVertex2f(-43, -20);

glEnd();


glBegin(GL_LINES);
glColor3ub(74, 74, 74);
glVertex2f(-45, -20);
glVertex2f(-39, -20);

glEnd();

glBegin(GL_LINES);
glColor3ub(74, 74, 74);
glVertex2f(-45, -20);
glVertex2f(-45, -17.5);

glEnd();

glBegin(GL_LINES);
glColor3ub(74, 74, 74);
glVertex2f(-45, -20);
glVertex2f(-45, -17.5);

glEnd();

glBegin(GL_LINES);
glColor3ub(74, 74, 74);
glVertex2f(-35, -20);
glVertex2f(-39, -20);

glEnd();

glBegin(GL_LINES);
glColor3ub(74, 74, 74);
glVertex2f(-35, -20);
glVertex2f(-35, -17.5);

glEnd();

glBegin(GL_LINES);
glColor3ub(255, 252, 252);
glVertex2f(-46, -19.5);
glVertex2f(-45, -19.5);

glEnd();

glBegin(GL_LINES);
glColor3ub(255, 252, 252);
glVertex2f(-38, -16);
glVertex2f(-38, -18);

glEnd();

glBegin(GL_LINES);
glColor3ub(255, 252, 252);
glVertex2f(-45, -16);
glVertex2f(-45, -18);

glEnd();

glBegin(GL_LINES);
glColor3ub(255, 252, 252);
glVertex2f(-43, -16.2);
glVertex2f(-43, -18);

glEnd();

glBegin(GL_LINES);
glColor3ub(255, 252, 252);
glVertex2f(-40, -16.2);
glVertex2f(-40, -18);

glEnd();



Circle(1.5f,20,-46, -20,0); //LeftTire
Circle(0.7f,20,-46, -20,208); //LeftTireRim
Circle(1.5f,20,-36, -20,0); //RightTire
Circle(0.7f,20,-36, -20,208); //RightTireRim
glPopMatrix();
glPopMatrix();
}




///Building Antena///
void buildingAntena()
{


    glPushMatrix();
    glBegin(GL_QUADS);       // left-building up antena
glColor3ub(100, 100, 100);
glVertex2f(40.5,10);
glVertex2f(36.5,10);
glVertex2f(36.5,11.5);
glVertex2f(40.5,11.5);
glEnd();

glBegin(GL_POLYGON);       // left-building up antena
glColor3ub(100, 100, 100);
glVertex2f(39,11.5);
glVertex2f(38,11.5);
glVertex2f(38,13.65);
glVertex2f(39,13.875);
glEnd();

//Antena
glPointSize(3);
glColor3ub(255,255,255);
CircleOneThirdFill(2,30,15,37.85,14,145);
glColor3ub(150,0,0);
CircleOneThirdFill(1.5,30,15,38,13.75,325);
glColor3ub(0,0,0);
CircleOneThirdFill(0.85,30,15,38,13.75,325);


glPopMatrix();

}




///Tower///
void Tower()
{
glLineWidth(5);
glPushMatrix();
glTranslatef(-6.5,0,0);
glBegin(GL_QUADS);       //tower Bottom
glColor3ub(159, 134, 186);

glVertex2f(-42,-15);
glVertex2f(-42,-13);
glVertex2f(-38,-13);
glVertex2f(-38,-15);
glEnd();

glBegin(GL_QUADS);       //tower Bottom
glColor3ub(188, 177, 199);

glVertex2f(-38,-13);
glVertex2f(-37,-13.5);
glVertex2f(-37,-15);
glVertex2f(-38,-15);

glEnd();

glBegin(GL_LINES);   // tower lines
glColor3ub(166, 80, 77);

glVertex2f(-38,-13); //Right Stand
glVertex2f(-38.5, 2.5);
glVertex2f(-41, -13); //Left Stand
glVertex2f(-40.5, 2.5);

glColor3ub(25, 25, 25);

glVertex2f(-40.5, 2.5); //Zig Zag 1
glVertex2f(-38.5, 0.95);

glVertex2f(-38.5, 0.95); //Zig Zag 2
glVertex2f(-40.5, -0.6);

glVertex2f(-40.5, -0.6); //3
glVertex2f(-38.5, -2.15);

glVertex2f(-38.5, -2.15); //4
glVertex2f(-40.5, -3.7);

glVertex2f(-40.5, -3.7); //5
glVertex2f(-38.2, -5.25);

glVertex2f(-38.25, -5.25); //6
glVertex2f(-40.7, -6.8);

glVertex2f(-40.7, -6.8);//7
glVertex2f(-38.15, -8.35);

glVertex2f(-38.15, -8.35); //8
glVertex2f(-41, -9.9);

glVertex2f(-41, -9.9); //9
glVertex2f(-38, -11.45);

glVertex2f(-38, -11.45); //10
glVertex2f(-41, -13);
glEnd();

Circle(0.85,10,-39.5,3.5,255); //Light

glBegin(GL_QUADS);       //tower
glColor3ub(140, 89, 27);
glVertex2f(-41,2.5);
glVertex2f(-40.5,3.5);
glVertex2f(-38.5,3.5);
glVertex2f(-38,2.5);
glEnd();
glPopMatrix();
}
//--------------------Tower End



///Big Planets///
void BigPlanets(){

  /*  if(isRocketinGalaxy)

    {

        glPushMatrix();
glTranslatef(BigPlanetPosition,0,0);
Circle(5,50,0,28,102, 102, 91,200);
Circle(5,50,70,-15,217, 205, 20,200);
Circle(5,50,140,0,217, 205, 20,200);
//Circle(10,50,200,0,56, 41, 53,200);
//Circle(15,50,-40,15,64, 64, 43,200);
//Circle(20,50,50,20,117, 106, 106,200);
//Circle(13.5,50,60,56, 41, 53,200);
//Circle(12,50,150,15,217, 205, 20,200);
//Circle(12,50,200,20,217, 205, 20,200);

glPopMatrix();



    }
*/





 if(isRocketinGalaxy)

    {

glPushMatrix();
glTranslatef(BigPlanetPosition,0,0);
Circle(7,25,15,20,166, 40, 90,185);
glBegin(GL_POLYGON);
glColor3ub(133, 96, 161); //Color
glVertex2f(18,18);
glVertex2f(19,19);
glVertex2f(18,22);
glVertex2f(15,24);
glVertex2f(17,22);
glVertex2f(15,22 );
glVertex2f(15,20);
glVertex2f(17,20 );
glEnd();

glBegin(GL_POLYGON);
glColor3ub(133, 96, 161); //Color
glVertex2f(15,16);
glVertex2f(17,17);
glVertex2f(16,19);
glVertex2f(14,18);
glVertex2f(13,19);
glVertex2f(12,17 );
glEnd();

glBegin(GL_POLYGON);
glColor3ub(133, 96, 161); //Color
glVertex2f(11,20);
glVertex2f(13,20);
glVertex2f(14,21);
glVertex2f(14,23);
glVertex2f(13,24);
glVertex2f(12,22);
glEnd();






glPopMatrix();

    }














}






///Small Planet///
///Small Planet///
void SmallPlanets(){
    if(isRocketinGalaxy)

    {

glPushMatrix();
glTranslatef(SmallPlanetPosition,10,0);
Circle(4,25,-15,-20,0,128,255,185);
glBegin(GL_POLYGON);
glColor3ub(56,158,53); //Color
glVertex2f(-18,-18);
glVertex2f(-19,-19);
glVertex2f(-18,-22);
glVertex2f(-15,-24);
glVertex2f(-17,-22);
glVertex2f(-15,-22 );
glVertex2f(-15,-20);
glVertex2f(-17,-20 );
glEnd();

glBegin(GL_POLYGON);
glColor3ub(56,158,53); //Color
glVertex2f(-15,-16);
glVertex2f(-17,-17);
glVertex2f(-16,-19);
glVertex2f(-14,-18);
glVertex2f(-13,-19);
glVertex2f(-12,-18.5 );
glEnd();

glBegin(GL_POLYGON);
glColor3ub(56,158,53); //Color
glVertex2f(-11,-20);
glVertex2f(-13,-20);
glVertex2f(-14,-21);
glVertex2f(-14,-23);
glVertex2f(-13,-23.5);
glVertex2f(-12,-22);
glEnd();




glPopMatrix();

    }



}


///Rocket LaunceSmoke///

void RocketLaunchSmoke(){
glColor4ub(138, 132, 132,150);

glPointSize(5);
glPushMatrix();
glTranslatef(0,-2,0);
glScalef(RocektSmokeSize,RocektSmokeSize,1);
CircleOneThird(4.5,70,25,0,-10,207);
CircleOneThird(2.5,70,25,-5,-8.5,195);
CircleOneThird(4,70,25,4,-7.5,215);

glPushMatrix();
glTranslatef(0,-3,0);
glScalef(RocektSmokeSize,RocektSmokeSize,1);
CircleOneThird(4.5,70,25,0,-10,207);
CircleOneThird(2.5,70,25,-5,-8.5,195);
CircleOneThird(4,70,25,4,-7.5,215);
glPopMatrix();

glPopMatrix();
}

///AsteroidFire///
void AsteroidFire(){
glColor4ub(138, 132, 132,150);

glPointSize(5);
glPushMatrix();
glTranslatef(0,140,0);
glScalef(RocektSmokeSize,RocektSmokeSize,1);
CircleOneThird(4.5,70,25,0,-10,207);
CircleOneThird(2.5,70,25,-5,-8.5,195);
CircleOneThird(4,70,25,4,-7.5,215);

glPushMatrix();
glTranslatef(0,140,0);
glScalef(RocektSmokeSize,RocektSmokeSize,1);
CircleOneThird(4.5,70,25,0,-10,207);
CircleOneThird(2.5,70,25,-5,-8.5,195);
CircleOneThird(4,70,25,4,-7.5,215);
glPopMatrix();

glPopMatrix();

}








///Draw Windmill///


void drawWindmill() {
	int i;
	glColor3ub(224,224,224);
	glBegin(GL_POLYGON);
	glVertex2f(-0.05f, 0);
	glVertex2f(0.05f, 0);
	glVertex2f(0.05f, 3);
	glVertex2f(-0.05f, 3);
	glEnd();
	glTranslatef(0, 3, 0);
	glRotated(frameNumber * (180.0/46), 0, 0, 1);
	   glColor3ub(224,224,224);
	for (i = 0; i < 3; i++) {
		glRotated(120, 0, 0, 1);  // Note: These rotations accumulate.
		glBegin(GL_POLYGON);
		glVertex2f(0,0);
		glVertex2f(0.5f, 0.1f);
		glVertex2f(1.5f,0);
		glVertex2f(0.5f, -0.1f);
		glEnd();
	}
}


///Windmill///

void Windmill()
{

	glPushMatrix();
	glTranslated(25,-15,0);
	glScaled(8,6,10);
	drawWindmill();
	glPopMatrix();




}


//---------------Windmill Ends



/*
void firstdisplay() {

//glClearColor(1.0f, 1.0f, 1.0f, 0.0f); // Set background color to black and opaque
//glClear(GL_COLOR_BUFFER_BIT); // Clear the color buffer (background)


glColor3f(0.0,1.0,1.0);
renderBitmapString(-43,-16.5,0,GLUT_BITMAP_HELVETICA_18,"American International University-Bangladesh");

renderBitmapString(-38,-18,0,GLUT_BITMAP_HELVETICA_12,"Kuratoli,Khilkhet,Dhaka");

glColor3f(1.0,1.0,0.0);
renderBitmapString(-40,-20,0,GLUT_BITMAP_TIMES_ROMAN_24," Computer Graphics Project");
renderBitmapString(-40,-23,0,GLUT_BITMAP_TIMES_ROMAN_24,"Rocket Survival in Galaxy ");

glColor3f(1.0,1.0,1.0);
renderBitmapString(-10,-19,0,GLUT_BITMAP_HELVETICA_18," Supervised by - Mahfujur Rahman");

glColor3f(0.0,0.0,0.0);
renderBitmapString(20,-16.5,0,GLUT_BITMAP_8_BY_13," Group Member - ");
renderBitmapString(20,-18,0,GLUT_BITMAP_8_BY_13," 1. Moonsatul Islam Moon     22-46796-1 ");
renderBitmapString(20,-20,0,GLUT_BITMAP_8_BY_13," 2. Saiful Alam              22-46795-1 ");
renderBitmapString(20,-22,0,GLUT_BITMAP_8_BY_13," 3. Maliha Binte Imam        22-46742-1 ");
renderBitmapString(20,-24,0,GLUT_BITMAP_8_BY_13," 4. Md Jahidul Hoque         22-46754-1 ");
renderBitmapString(20,-26,0,GLUT_BITMAP_8_BY_13," 5. Md Abdullah Al Noman     22-46745-1 ");

glColor3f(1.0,1.0,1.0);
renderBitmapString(-1,-14.5,0,GLUT_BITMAP_TIMES_ROMAN_24,"Click to Launch Rocket");




}
*/















///Asteroids///





void Asteroids()
{

    if(isRocketinGalaxy)


    {
/*

          glPushMatrix();
        // glRotatef(NasaCircleAngle*5,1,0,0);
         glTranslatef(AsteroidPosition,0,0);
         glPushMatrix();
         glTranslatef(0,0,0);
         glLineWidth(0.1);

         glBegin(GL_POLYGON);
         glColor3ub(128,128,128);
         glVertex2f(-2,10);
         glVertex2f(-4,8);
         glVertex2f(-3,6);
         glVertex2f(-1,5);
         glVertex2f(1,6);
         glVertex2f(0,10);
         glEnd();

         glBegin(GL_POLYGON);
         glColor3ub(192,192,192);
         glVertex2f(-2,9);
         glVertex2f(-3,7);
         glVertex2f(-2,6);
         glVertex2f(1,8);
         glVertex2f(0,9);
         glEnd();

         glBegin(GL_POLYGON);
         glColor3ub(238,246,7);
         glVertex2f(-1,10);
         glVertex2f(-1,5);
         glVertex2f(25,7);
         glEnd();

         glBegin(GL_POLYGON);
         glColor3ub(229,230,197);
         glVertex2f(-1,10);
         glVertex2f(-1,5);
         glVertex2f(15,7);
         glEnd();





         glPopMatrix();
         glPopMatrix();

*/



          glPushMatrix();
        // glRotatef(NasaCircleAngle*5,1,0,0);
         glTranslatef(AsteroidPosition,0,0);
         glPushMatrix();
         glTranslatef(0,0,0);
         glLineWidth(0.1);

         glBegin(GL_POLYGON);
         glColor3ub(128,128,128);
         glVertex2f(-2,3);
         glVertex2f(-4,1);
         glVertex2f(-3,-1);
         glVertex2f(-1,-2);
         glVertex2f(1,-1);
         glVertex2f(0,3);
         glEnd();

         glBegin(GL_POLYGON);
         glColor3ub(192,192,192);
         glVertex2f(-2,2);
         glVertex2f(-3,0);
         glVertex2f(-2,-1);
         glVertex2f(1,1);
         glVertex2f(0,2);
         glEnd();

         glBegin(GL_POLYGON);
         glColor3ub(238,246,7);
         glVertex2f(-1,3);
         glVertex2f(-1,-2);
         glVertex2f(25,0);
         glEnd();

         glBegin(GL_POLYGON);
         glColor3ub(229,230,197);
         glVertex2f(-1,3);
         glVertex2f(-1,-2);
         glVertex2f(15,0);
         glEnd();





         glPopMatrix();
         glPopMatrix();







    }


}




















void Asteroids2()
{

    if (isRocketinGalaxy )
    {

        /*

  glPushMatrix();

glTranslatef(AsteroidPosition2,0,0);

Circle(5,50,70,-15,217, 205, 20,200);


glPopMatrix();
*/
/*
  glPushMatrix();

glTranslatef(AsteroidPosition2,0,0);

    glColor3ub(240, 226, 4);
glPushMatrix();
glTranslatef(69.9,-15,0);
glRotatef(NasaCircleAngle*5,0,0,1);
glPointSize(7.5);
CircleOneThird(5.15,60,30,0,0,0);
glPopMatrix();
   glColor3ub(227, 84, 28);
glPushMatrix();
glTranslatef(70,-15.5,0);
glRotatef(NasaCircleAngle*5,0,0,1);
glPointSize(8.5);
CircleOneThird(5.15,60,30,0,0,0);
glPopMatrix();



Circle(5,10,70,-15, 158, 111, 45,200); //NASA Logo Circle
CirclePoints(1.85,7,70, -15,3,125); //Circle Points
CirclePoints(1.5,7,70, -15,6,125); //Circle Points
CirclePoints(3,15, 70,-15,9,191); //Circle Points
CirclePoints(4.5,30,70, -15,7,71); //Circle Points

glPopMatrix();


*/


          glPushMatrix();
        // glRotatef(NasaCircleAngle*5,1,0,0);
         glTranslatef(AsteroidPosition2,0,0);
         glPushMatrix();
         glTranslatef(0,0,0);
         glLineWidth(0.1);


glBegin(GL_POLYGON);
         glColor3ub(128,128,128);
         glVertex2f(9,0);
         glVertex2f(9,-2);
         glVertex2f(14,-2);
         glVertex2f(14,0);
         glVertex2f(11,2);
         glEnd();

         glBegin(GL_POLYGON);
         glColor3ub(128,128,128);
         glVertex2f(9,-1);
         glVertex2f(12,-2);
         glVertex2f(13,-1);
         glVertex2f(12,1);
         glVertex2f(11,1);
         glEnd();

         glBegin(GL_POLYGON);
         glColor3ub(238,246,7);
         glVertex2f(11,2);
         glVertex2f(13,-1);
         glVertex2f(11,-3);
         glVertex2f(38,0);
         glEnd();


         glBegin(GL_POLYGON);
         glColor3ub(229,230,197);
         glVertex2f(11,2);
         glVertex2f(13,-1);
         glVertex2f(11,-3);
         glVertex2f(26,0);
         glEnd();





         glPopMatrix();
         glPopMatrix();



    }


}


void Asteroids3()
{

    if ( isRocketinGalaxy)

    {
/*
          glPushMatrix();

glTranslatef(AsteroidPosition3,0,0);

    //    if(isAsteroidStart){AsteroidFire();}

Circle(5,50,140,0,191, 29, 29,200);

glPopMatrix();

*/



glPushMatrix();

glTranslatef(AsteroidPosition3,0,0);

    glColor3ub(224, 222, 218);
glPushMatrix();
glTranslatef(139.9,0,0);
glRotatef(NasaCircleAngle*5,0,0,1);
glPointSize(7.5);
CircleOneThird(5.15,60,30,0,0,0);
glPopMatrix();
   glColor3ub(173, 170, 163);
glPushMatrix();

glTranslatef(140,0.5,0);
glRotatef(NasaCircleAngle*5,0,0,1);
glPointSize(8.5);
CircleOneThird(5.15,60,30,0,0,0);
glPopMatrix();



Circle(5,10,140,0, 61, 60, 58,200);


CirclePoints(1.85,7,140, 0,3,125);
CirclePoints(1.5,7,140, 0,6,125);
CirclePoints(3,15, 140,0,9,191);
CirclePoints(4.5,30,140, 0,7,71);

glPopMatrix();





    }



}



































void GameOverDisplay()

{

    isRocketCrashed=true;



     glBegin(GL_QUADS);
   glColor3f(0.0,1.0,1.0);
glVertex2f(-50,-30);
glVertex2f(-50,30);
glVertex2f(50,30);
glVertex2f(50,-30);
glEnd();
        glColor3f(1.0,0.0,0.0);
        renderBitmapString(0,10,0,GLUT_BITMAP_HELVETICA_18," ROCKET CRASHED!!!");
       // renderBitmapString(-5,-25,0,GLUT_BITMAP_HELVETICA_18," Your Score & Level");
        //glColor3f(1.0,1.0,1.0);
        renderBitmapString(-20,2,0,GLUT_BITMAP_TIMES_ROMAN_24,"You");
        renderBitmapString(5,2,0,GLUT_BITMAP_TIMES_ROMAN_24,"scored:");
        renderBitmapString(15,2,0,GLUT_BITMAP_TIMES_ROMAN_24,scs);
        glutSwapBuffers();
        glFlush();


        printf("\nROCKET CRASHED\n\n");
        printf("%s\You scored  %s",scs);
        printf("\n\nClose the console window to exit...\n");
//getch();
//exit(15);


}













///Asteroid Ends///

void ScoreBoard()
{


if(isRocketinGalaxy )
{



glPushMatrix();
           // glColor3f(0.0,0.5,0.7);
        //glRectf(0.0,0.0,50.0,5.0);      //ceil
        //glRectf(0.0,100.0,100.0,90.0);    //floor

//glBegin(GL_POLYGON);
//glColor3f(0.0,0.5,0.7); //Color
//glVertex2f(50,30);
//glVertex2f(50,24);
//glVertex2f(35,24);
//glVertex2f(35,30);
//glEnd();


        glColor3f(1.0,1.0,1.0);   //score
        renderBitmapString(40,28,0,GLUT_BITMAP_TIMES_ROMAN_24,"Score:");
//glColor3f(0.7,0.7,0.7);

        sprintf(slevel,"%d",level);   //level
        renderBitmapString(40,26,0,GLUT_BITMAP_TIMES_ROMAN_24,"Level:");

         // renderBitmapString(35.5,24,0,GLUT_BITMAP_HELVETICA_18,"Previous Score:");

       // glTranslatef(0.0,RocketPositionY,0.0);
        //glTranslatef(0.0,RocketPositionY,0.0);

glPopMatrix();


if (!isRocketCrashed)


{



    //on every increase by 50 in score in each level
        if(sci%50==0&&lflag==1)
        {
            lflag=0; //make level_flag=0
            level++;//increase level by 1
            RocketMovemenetSpeed+=0.01;
            AsteroidMoveSpped3+=0.04;//increase speed
            AsteroidMoveSpped2+=0.04;
            AsteroidMoveSpped+=0.04;
            StarsMoveSpeed+=0.04;
            SmallPlanetMoveSpeed+=0.04;
            BigPlanetMoveSpeed+=0.04;

        }

//within every level make level_flag=1
        else if(sci%50!=0&&lflag!=1)
        {
            lflag=1;
        }

        renderBitmapString(46.5,26,0,GLUT_BITMAP_TIMES_ROMAN_24,slevel);

        scf+=0.025;              //so less as program run very fast
        sci=(int)scf;
        sprintf(scs,"%d",sci);
//from int to char convertion to display score

        renderBitmapString(46.5,28,0,GLUT_BITMAP_TIMES_ROMAN_24,scs);



       // glTranslatef(0.0,RocketPositionY,0.0);
        //glTranslatef(0.0,RocketPositionY,0.0);



/*


        FILE *fptr;
        fptr= fopen("score.txt","r");

        if(fptr != NULL){
            fgets(content,1000,fptr);

        //c=(int)content;
       sprintf(content,"%d",hs);
            printf("%s",content);

        }
        else{
               printf(" File Open Unsuccesful");

        }

   renderBitmapString(35.5,24,0,GLUT_BITMAP_HELVETICA_18,content);

*/






}



       ///GameOver Checking///
    if (





       (i>=(30/RocketMovemenetSpeed)||i<=(-30/RocketMovemenetSpeed)) /// 30/ speed///






        ||



        ((( (int)AsteroidPosition2+14 == (int) RocketPosition )
          ||
          ( (int)AsteroidPosition2+14 == (int) RocketPosition+5 )
          ||
          ( (int)AsteroidPosition2+14 == (int) RocketPosition+7 )
           ||
          ( (int)AsteroidPosition2+14 == (int) RocketPosition-7 )
           ||
          ( (int)AsteroidPosition2+14 == (int) RocketPosition-5 )








          )








           && ( ((int)RocketPositionY==0 )
                                                                    || ((int)RocketPositionY==1 )
                                                                     ||  ((int)RocketPositionY==2 )
                                                                    // ||  ((int)RocketPositionY==3 )
                                                                   //  ||   ((int)RocketPositionY==4 )
                                                                  //  ||   ((int)RocketPositionY==5 )
                                                                    //||   ((int)RocketPositionY==-1 )                                                                    || ((int)RocketPositionY==1 )
                                                                     ||  ((int)RocketPositionY==-2 )
                                                                     //||  ((int)RocketPositionY==-3 )
                                                                     //||   ((int)RocketPositionY==-4 )
                                                                    //||   ((int)RocketPositionY==-5 )

                                                            ) )





        ||



        ((( (int)AsteroidPosition-2 == (int) RocketPosition )
          ||
          ( (int)AsteroidPosition-2 == (int) RocketPosition+5 )
          ||
          ( (int)AsteroidPosition-2 == (int) RocketPosition+7 )
           ||
          ( (int)AsteroidPosition-2 == (int) RocketPosition-7 )
           ||
          ( (int)AsteroidPosition-2 == (int) RocketPosition-5 )








          )








           && ( ((int)RocketPositionY==0 )
                                                                    || ((int)RocketPositionY==1 )
                                                                     ||  ((int)RocketPositionY==2 )
                                                                    // ||  ((int)RocketPositionY==3 )
                                                                    // ||   ((int)RocketPositionY==4 )
                                                                 //   ||   ((int)RocketPositionY==5 )
                                                                    ||   ((int)RocketPositionY==-1 )                                                                    || ((int)RocketPositionY==1 )
                                                                     ||  ((int)RocketPositionY==-2 )
                                                                     //||  ((int)RocketPositionY==-3 )
                                                                    // ||   ((int)RocketPositionY==-4 )
                                                                   // ||   ((int)RocketPositionY==-5 )

                                                            ) )







||



        ((( (int)AsteroidPosition3+136 == (int) RocketPosition )
          ||
          ( (int)AsteroidPosition3+136 == (int) RocketPosition+5 )
          ||
          ( (int)AsteroidPosition3+136 == (int) RocketPosition+7 )
           ||
          ( (int)AsteroidPosition3+136== (int) RocketPosition-7 )
           ||
          ( (int)AsteroidPosition3+136 == (int) RocketPosition-5 )








          )








           && ( ((int)RocketPositionY==0 )
                                                                    || ((int)RocketPositionY==1 )
                                                                     ||  ((int)RocketPositionY==2 )
                                                                     ||  ((int)RocketPositionY==3 )
                                                                     ||   ((int)RocketPositionY==4 )
                                                                    ||   ((int)RocketPositionY==5 )
                                                                    ||   ((int)RocketPositionY==-1 )                                                                    || ((int)RocketPositionY==1 )
                                                                     ||  ((int)RocketPositionY==-2 )
                                                                     ||  ((int)RocketPositionY==-3 )
                                                                     ||   ((int)RocketPositionY==-4 )
                                                                    ||   ((int)RocketPositionY==-5 )

                                                            ) )












       )

    {

        isRocketCrashed=true;



AfterCrashsound();


     glBegin(GL_QUADS);
   glColor3f(0.0,1.0,1.0);
glVertex2f(-50,-30);
glVertex2f(-50,30);
glVertex2f(50,30);
glVertex2f(50,-30);
glEnd();
        glColor3f(1.0,0.0,0.0);
        renderBitmapString(0,10,0,GLUT_BITMAP_HELVETICA_18," ROCKET CRASHED!!!");
       // renderBitmapString(-5,-25,0,GLUT_BITMAP_HELVETICA_18," Your Score & Level");
        //glColor3f(1.0,1.0,1.0);
        renderBitmapString(0,2,0,GLUT_BITMAP_TIMES_ROMAN_24,"You");
        renderBitmapString(5,2,0,GLUT_BITMAP_TIMES_ROMAN_24,"scored:");
        renderBitmapString(15,2,0,GLUT_BITMAP_TIMES_ROMAN_24,scs);

                renderBitmapString(0,-5,0,GLUT_BITMAP_TIMES_ROMAN_24,"Level Reached :");
                 renderBitmapString(15,-5,0,GLUT_BITMAP_TIMES_ROMAN_24,slevel);

                renderBitmapString(-10,-15,0,GLUT_BITMAP_TIMES_ROMAN_24," - Close Window Button - ");


        glutSwapBuffers();
        glFlush();



       //  printf("\nROCKET CRASHED\n\n");
        //printf("%s\You scored  %s",scs);
        //printf("\n\nClose the console window to exit...\n");





        //printf("\nROCKET CRASHED\n\n");
       // printf("%s\You scored  %s",scs);
        //printf("\n\nClose the console window to exit...\n");
          //      glutSwapBuffers();
        //glFlush();
//getch();
//exit(15);




    }







}






}




















///Print Function | (All Shapes Functions Goes Here)
void PrintFunction()
{

    ///Layer 1 - Background///
    glPushMatrix();
    glTranslatef(0,BackgroundPosition,0);

    Sky();
    Cloud();
    Building();
    BuildingWindows();
        RocketHolder();
   Tower();
        Tree();
        Windmill();
        //drawTurbine();

    Road();
    RoadLines();
     //firstdisplay();
        Car();
        Lorry();


    Stars();
    // SmallPlanets();
   // firstdisplay();
   buildingAntena();
Nasa();

    glPopMatrix();

    ///Layer 2 - Rocket///

    SmallPlanets();
BigPlanets();

    Rocket();


        glPushMatrix();
    glTranslatef(0,BackgroundPosition,0);
   // BigPlanets();
   // ScoreBoard();
    //GradientEffect(); ///Gradient Layer 3
    //Asteroids3();
    glPopMatrix();

    //SmallPlanets();
    // BigPlanets();
    Asteroids();
    Asteroids2();
    Asteroids3();
       ScoreBoard();
//gamOverDisplay();


}



///...............................................UPDATE............................................... .///

///Car Move Animation///
void CarMovement(int value){

if(!paused)
{
    if(CarPosition < 100){ CarPosition += CarMoveSpeed; }
else{
        CarPosition = -100;

        if(CarAngle == 0){CarAngle = 180;}
        else { CarAngle = 0;}
}
glutPostRedisplay();
glutTimerFunc(10, CarMovement, 0);
}
}


///Lorry Move Animation///
void LorryMovement(int value){

if(!paused)
{
    if(LorryPosition < 100){ LorryPosition += LorryMoveSpeed; }
else{
        LorryPosition = -100;

        if(LorryAngle == 0){LorryAngle = 180;}
        else { LorryAngle = 0;}
}
glutPostRedisplay();
glutTimerFunc(10, LorryMovement, 0);
}
}

///Rocket Window Animation///
void RocketWindowAnimation(int value)
{
    if(!paused)

    {
           if(isRocketinGalaxy){RocketWindowSpinSpeed = RocketWindowSpinSpeedFixed*25;}
   else{RocketWindowSpinSpeed = RocketWindowSpinSpeedFixed; }

   if(RocketWindowAngle < 360){ RocketWindowAngle +=RocketWindowSpinSpeed;}
   else{RocketWindowAngle = 0;}
   glutPostRedisplay();
   glutTimerFunc(10,RocketWindowAnimation,0);
    }

}
//------------Rocket Window Animation End


///Big Planet Move Animation///
void BigPlanetMoveAnimation(int value)
{

if (!paused)
{

    if(!isRocketCrashed )

    {
           if(BigPlanetPosition > -195){BigPlanetPosition -= BigPlanetMoveSpeed;}
   else{BigPlanetPosition = 110;}
   glutPostRedisplay();
   glutTimerFunc(10,BigPlanetMoveAnimation,0);


    }
}



}
///Asteroid Animation///

void Asteroid1Animation(int value)
{
if (!paused)
{
        if(!isRocketCrashed)

    {

           if(AsteroidPosition > -195){AsteroidPosition -= AsteroidMoveSpped;}
   else{AsteroidPosition = 110;}
   glutPostRedisplay();
   glutTimerFunc(10,Asteroid1Animation,0);

    }
}


}
void Asteroid1Animation2(int value)
{
if(!paused)
{
        if(!isRocketCrashed )
    {

           if(AsteroidPosition2 > -195){AsteroidPosition2 -= AsteroidMoveSpped2;}
   else{AsteroidPosition2 = 110;}
   glutPostRedisplay();
   glutTimerFunc(10,Asteroid1Animation2,0);
    }
}



}

void Asteroid1Animation3(int value)
{

if(!paused)
{
        if(!isRocketCrashed)

    {
        if(AsteroidPosition3 > -195){AsteroidPosition3 -= AsteroidMoveSpped3;}
   else{AsteroidPosition3 = 110;}
   glutPostRedisplay();
   glutTimerFunc(10,Asteroid1Animation3,0);


    }
}

}





///Small Planet Move Animation///
void SmallPlanetMoveAnimation(int value)
{
if (!paused)

{
        if(!isRocketCrashed )

    {
         if(SmallPlanetPosition > -155){SmallPlanetPosition -= SmallPlanetMoveSpeed;}
   else{SmallPlanetPosition = 100;}
   glutPostRedisplay();
   glutTimerFunc(10,SmallPlanetMoveAnimation,0);


    }
}



}

///Cloud Animation///
void CloudAnimation(int value)
{
if(!paused)
{

    if(CloudSize > 0.5f && !isCloudSmall){ CloudSize -= CloudSizeChanger;}
else{ isCloudSmall = true;}

if(CloudSize < 1 && isCloudSmall){ CloudSize += CloudSizeChanger;}
else{ isCloudSmall = false;}

glutPostRedisplay();
glutTimerFunc(50,CloudAnimation,0);
}
}


///Windmill Animation///

void doFrame(int v) {
    if(!paused)

    {
    frameNumber++;
    glutPostRedisplay();
    glutTimerFunc(30,doFrame,0);

    }

}



///Rocket Smoke Animation///
void RocketSmokeAnimation(int value)
{
if(!paused)

{
    ///Stop Rocket Smoke

if(RocektSmokeSize < 0.55){RocektSmokeSize+=RocektSmokeSizeChanger;}
else{RocektSmokeSize = 0.15;}

glutPostRedisplay();
glutTimerFunc(10,RocketSmokeAnimation,0);
}

}

/// Asteroid Fire///

void AsteroidFireAnimation(int value)
{


if(!paused)
{


if(AsteroidFireSize < 0.55){AsteroidFireSize+=AsteroidSizeChanger;}
else{AsteroidFireSize = 0.15;}

glutPostRedisplay();
glutTimerFunc(10,AsteroidFireAnimation,0);
}
}






//-----------------------Rocket Smoke Animation End
///Rocket In Galaxy///
void RocketInGalaxy(int value)
{
if(!paused)
{
    //Rotate
if(RocketAngle>-90){RocketAngle -= RocketSpinSpeed;}
else{RocketAngle = -90;}
//Scale Small & Translate To Left
if(RocketAngle == -90){
if(RocketPosition > -40){ RocketPosition -= RocketMoveSpeed*2;}

else {RocketPosition = -40;    }
if(RocketSize > 0.7){ RocketSize -= RocketSizeChanger;}
else {RocketSize = 0.7;}
}









if(!(RocketPosition == -40)){
glutPostRedisplay();
glutTimerFunc(10,RocketInGalaxy, 0);
}else{
    ///Speed Change - Increase///
    //Press 'Q' To Increase Speed
    isProcessing = false;
    canRocketControl = true;
}


}

}
//------------------------Rocket In Galaxy End
///Rocket In Ground///
void BackgroundTowardGround(int);
void RocketInGround(int value)
{


if (!paused)
{

    //Scale Small & Translate To Left
if(RocketPosition < 0){ RocketPosition += RocketMoveSpeed;}else {RocketPosition = 0;}
if(RocketSize < 1){ RocketSize += RocketSizeChanger;} else {RocketSize = 1;}

//Reset Rocket Y Position
if(RocketPositionY < 0){ RocketPositionY += RocketMoveSpeed;}
else if(RocketPositionY > 0){ RocketPositionY -= RocketMoveSpeed;}
else {RocketPositionY = 0;}

//Rotate
if((RocketPosition == 0)){
///Speed Change - Decrease///
BigPlanetMoveSpeed = 0.15;
SmallPlanetMoveSpeed = 0.065;
if(RocketAngle < 0){RocketAngle += RocketSpinSpeed;}
else{RocketAngle = 0;}
}
if(!(RocketAngle == 0)){
glutPostRedisplay();
glutTimerFunc(10,RocketInGround, 0);
}
else{
glutTimerFunc(10, BackgroundTowardGround, 0);
}


}


}

void BackgroundTowardGround(int value){
    if (!paused)

    {
        if(BackgroundPosition < FinalDestination){ BackgroundPosition +=BackgroundMoveSpeed;}
else{BackgroundPosition = FinalDestination;}

glutPostRedisplay();

///Run Only Once After Rocket's Landing
if(BackgroundPosition == FinalDestination){
isProcessing = false;
isRocketinGalaxy = false;
isStartRocketSmoke=false;
Groundsound();



}

if(isRocketinGalaxy){
glutTimerFunc(10, BackgroundTowardGround, 0);
}
    }


}


///Background Toward Galaxy///
void BackgroundTowardGalaxy(int value){
if (!paused)


{


    if(BackgroundPosition > FinalDestination){ BackgroundPosition -=BackgroundMoveSpeed;}
else{BackgroundPosition = FinalDestination;}

glutPostRedisplay();

if(BackgroundPosition == FinalDestination){
isRocketinGalaxy = true;

glutTimerFunc(10,RocketInGalaxy,0);
}

if(!isRocketinGalaxy){
glutTimerFunc(10, BackgroundTowardGalaxy, 0);
}

}



}
//-----------------Background Toward Galaxy End
/// Nasa Circle///

void NasaCircleAnimation(int value)
{


    if(!paused)
    {
           if(NasaCircleAngle < 360){ NasaCircleAngle += NasaCircleSpinSpeed;}
   else{NasaCircleAngle = 0;}
   glutPostRedisplay();
   glutTimerFunc(10,NasaCircleAnimation,0);

    }

}


/// Windmill Circle///

void WindmillfansAnimation(int value)
{

    if(!paused)

    {
           if(WindmillRotateAngle < 360){ WindmillRotateAngle += WindmillSpinSpeed;}
   else{WindmillRotateAngle = 0;}
   glutPostRedisplay();
   glutTimerFunc(10,WindmillfansAnimation,0);


    }


}





///Stars Move///
void StarsMove(int value){

    if(!paused)


    {
        //paused=false;

            if(StarsPosition > -65){
    StarsPosition-=StarsMoveSpeed;
    StarsAngel = 0;
    }
    else
    {
      StarsPosition = 0;
    }
    glutPostRedisplay();
    glutTimerFunc(10,StarsMove, 0);

    }


}

///Main Update | (All Update Functions Goes Here)
void UpdateFunctions()
{


 glutTimerFunc(10,CarMovement, 0);
   glutTimerFunc(10,LorryMovement, 0);
  glutTimerFunc(10,StarsMove, 0);
 glutTimerFunc(10,RocketWindowAnimation,0);
   glutTimerFunc(10,NasaCircleAnimation,0);
    glutTimerFunc(200,doFrame,0);
  glutTimerFunc(50,CloudAnimation,0);
 glutTimerFunc(10,BigPlanetMoveAnimation,0);
 glutTimerFunc(10,Asteroid1Animation,0);
   glutTimerFunc(10,Asteroid1Animation2,0);
  glutTimerFunc(10,Asteroid1Animation3,0);
  glutTimerFunc(10,AsteroidFireAnimation,0);
  glutTimerFunc(10,SmallPlanetMoveAnimation,0);
 glutTimerFunc(10,RocketSmokeAnimation,0);
 glutTimerFunc(10, BackgroundTowardGround, 0);

}






void moveHeliU(void)
{

    if (!paused)


    {
            if(!isRocketCrashed)

    {
            //RocketPositionY+=0.08;
   RocketPositionY+=RocketMovemenetSpeed;
    i++;
    glutPostRedisplay();

    }

    }




}

void moveHeliD()
{


    if (!paused)


    {
           if(!isRocketCrashed)
   {

          // RocketPositionY-=0.08;
   RocketPositionY-=RocketMovemenetSpeed;
  i--;
    glutPostRedisplay();


   }
    }







}






















///----------------------------------------------------------------------------------------///


void firstdisplay() {




isFirstDisplay=true;
//Groundsound();
glPushMatrix();

//glTranslatef(-150,0,0);


  // glClear(GL_COLOR_BUFFER_BIT);
glClearColor(0.74f, 0.76f, 0.72f, 1.0f); // Set background color to black and opaque
glClear(GL_COLOR_BUFFER_BIT); // Clear the color buffer (background)


glColor3f(1.0,0.0,0.0);
renderBitmapString(-45,15,0,GLUT_BITMAP_TIMES_ROMAN_24,"American International University-Bangladesh");

renderBitmapString(-38,12.5,0,GLUT_BITMAP_9_BY_15,"Kuratoli,Khilkhet,Dhaka");

glColor3f(0.0,1.0,0.0);
renderBitmapString(-40,9.5,0,GLUT_BITMAP_TIMES_ROMAN_24," Computer Graphics Project");
renderBitmapString(-40,5.5,0,GLUT_BITMAP_TIMES_ROMAN_24,"Rocket Survival in Galaxy ");

glColor3f(1.0,1.0,1.0);
renderBitmapString(-39,2.5,0,GLUT_BITMAP_TIMES_ROMAN_24," Supervised by - Mahfujur Rahman");

glColor3f(0.0,0.0,0.0);
renderBitmapString(-43,0.0,0,GLUT_BITMAP_HELVETICA_18,  " Contributors - ");
renderBitmapString(-43,-3,0,GLUT_BITMAP_TIMES_ROMAN_24, " 1. Moonsatul Islam Moon ");
renderBitmapString(-43,-5,0,GLUT_BITMAP_TIMES_ROMAN_24, " 2. Saiful Alam          ");
renderBitmapString(-43,-7,0,GLUT_BITMAP_TIMES_ROMAN_24, " 3. Maliha Binte Imam    ");
renderBitmapString(-43,-9,0,GLUT_BITMAP_TIMES_ROMAN_24, " 4. Md Jahidul Hoque     ");
renderBitmapString(-43,-11,0,GLUT_BITMAP_TIMES_ROMAN_24," 5. Md Abdullah Al Noman ");


renderBitmapString(-25,-3,0,GLUT_BITMAP_TIMES_ROMAN_24, " 22-46796-1 ");
renderBitmapString(-25,-5,0,GLUT_BITMAP_TIMES_ROMAN_24, " 22-46795-1 ");
renderBitmapString(-25,-7,0,GLUT_BITMAP_TIMES_ROMAN_24, " 22-46742-1 ");
renderBitmapString(-25,-9,0,GLUT_BITMAP_TIMES_ROMAN_24, " 22-46754-1 ");
renderBitmapString(-25,-11,0,GLUT_BITMAP_TIMES_ROMAN_24," 22-46745-1 ");

glColor3f(0.0,0.0,0.0);
renderBitmapString(-1,0.5,0,GLUT_BITMAP_TIMES_ROMAN_24," 1. Right Click for Game Launch  ");
renderBitmapString(-1,-5,0,GLUT_BITMAP_TIMES_ROMAN_24," 2.  Press 'C' for Game Information ");



//renderBitmapString(-0,-15,0,GLUT_BITMAP_TIMES_ROMAN_24," Press 'C' for Game Controls Info ");

/*

glColor3f(0.0,0.0,0.0);
renderBitmapString(-13,-15,0,GLUT_BITMAP_HELVETICA_18," Controls Information ");
renderBitmapString(-13,-17,0,GLUT_BITMAP_HELVETICA_12," Don't Collision with Asteroid and Don't go outside of the Display ");


glColor3f(0.0,0.0,0.0);
//renderBitmapString(-43,0.0,0,GLUT_BITMAP_HELVETICA_18,  " Contributors - ");
renderBitmapString(-13,-20,0,GLUT_BITMAP_HELVETICA_12, " 1. Press 'W' for Up movement ");
renderBitmapString(-13,-23,0,GLUT_BITMAP_HELVETICA_12, " 2. Press 'S' for Down movement");
renderBitmapString(-13,-26,0,GLUT_BITMAP_HELVETICA_12, " 3. Left Click For Rocket Launch");



*/







 glutTimerFunc(10, BackgroundTowardGround, 0);
glutSwapBuffers();

glFlush();


glPopMatrix();

}


void ControlsInfo()

{




glPushMatrix();

//glTranslatef(-150,0,0);


  // glClear(GL_COLOR_BUFFER_BIT);
glClearColor(0.74f, 0.76f, 0.72f, 1.0f); // Set background color to black and opaque
glClear(GL_COLOR_BUFFER_BIT); // Clear the color buffer (background)




glColor3f(1.0,1.0,0.0);
renderBitmapString(-15,20,0,GLUT_BITMAP_TIMES_ROMAN_24," Game Name : Rocket Survival in Galaxy ");
renderBitmapString(-5,10,0,GLUT_BITMAP_TIMES_ROMAN_24," Controls Information ");
renderBitmapString(-13,5,0,GLUT_BITMAP_HELVETICA_18," Don't Clash with Asteroid and Don't go outside of the Display ");


glColor3f(0.0,0.0,0.0);
//renderBitmapString(-43,0.0,0,GLUT_BITMAP_HELVETICA_18,  " Contributors - ");
renderBitmapString(-13,-1,0,GLUT_BITMAP_TIMES_ROMAN_24, " 1. Press 'W' for Up movement ");
renderBitmapString(-13,-4,0,GLUT_BITMAP_TIMES_ROMAN_24, " 2. Press 'S' for Down movement");
;
renderBitmapString(-13,-7,0,GLUT_BITMAP_TIMES_ROMAN_24, " 3. Press 'P' for Pause Game ");
renderBitmapString(-13,-10,0,GLUT_BITMAP_TIMES_ROMAN_24, " 4. Right Click For Rocket Launce Page");
renderBitmapString(-13,-13,0,GLUT_BITMAP_TIMES_ROMAN_24, " 5. After that Left Click For Rocket Launch");


renderBitmapString(20,-1,0,GLUT_BITMAP_TIMES_ROMAN_24, " Press 'H' for sound ");


renderBitmapString(-0,-20,0,GLUT_BITMAP_TIMES_ROMAN_24," Press 'B' for Back ");


 glutTimerFunc(10, BackgroundTowardGround, 0);
glutSwapBuffers();

glFlush();


glPopMatrix();





}






void inttDefaultDisplay()
{
	glClearColor(1.0f, 1.0f, 1.0f, 1.0f); 				             // Set Background Color
	glPointSize(5.0f);                    				             // Set Point Size (Default)
	glLineWidth(5.0f);                    				             // Set Lind Width (Default)
	glColor3ub(0, 0, 0);                  				             // Set Color (Default)
    glOrtho(-DisplaySizeX,DisplaySizeX,-DisplaySizeY,DisplaySizeY,-10,10); // Set "Ortho"
	glEnable(GL_BLEND);                   				             //Enable Blend
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);               //Enable Blend
}







void display()
{
    isFirstDisplay=false;
    glClear(GL_COLOR_BUFFER_BIT);         			   // Set "clearing"

    PrintFunction();

                        // Print Shapes
    glutSwapBuffers();                                 // Scene Change Function
}






void mouse(int button,int state,int x,int y)
{

    if (!paused)


    {


switch(button)
{

        if(!isProcessing )
{

case GLUT_LEFT_BUTTON:
{
if(state==GLUT_DOWN && !isProcessing && !isRocketinGalaxy && !isRocketCrashed && !isFirstDisplay ){
isProcessing = true;        ///Start Process - Rocket toward Galaxy
isStartRocketSmoke = true; ///Start Rocket Smoke
AfterLauncesound();

FinalDestination = -180;
glutTimerFunc(10, BackgroundTowardGalaxy, 0);
}
} break;



case GLUT_RIGHT_BUTTON:
{



      if(state==GLUT_DOWN  ){
//isProcessing = true;
//canRocketControl = false;
//FinalDestination = 0;
//glutHideWindow();
//glutSetWindow(display);
//glutTimerFunc(10,RocketInGround, 0);

if(isFirstDisplay)


{
   // glClear(GL_COLOR_BUFFER_BIT);

glClear(GL_COLOR_BUFFER_BIT);
  // glutHideWindow();
   //glutSetWindow(display);
//   glutGetWindow(display);
    glutDisplayFunc(display);


}


//glutPostRedisplay();


}









} break;


default:
    break;
}


}



    }


}

















void keyboard(unsigned char key, int x, int y)
{


    if (!isRocketCrashed)
    {

    if(canRocketControl)
{


if(key=='w' || key=='W')
{
//RocketPositionY+=RocketMoveSpeed*15;
glutIdleFunc(moveHeliU);
/*
    RocketPositionY+=0.5;
    i++;
    glutPostRedisplay();

    */
}
if(key=='s' || key=='S')
{
//RocketPositionY-=RocketMoveSpeed*15;
glutIdleFunc(moveHeliD);
/*
    RocketPositionY-=0.5;
  i--;
    glutPostRedisplay();
    */
}




}

if (isFirstDisplay)
{

        if(key=='c' || key=='C'){


    glClear(GL_COLOR_BUFFER_BIT);         			   // Set "clearing"
//   glutIdleFunc(ControlsInfo);
//ControlsInfo();
glutDisplayFunc(ControlsInfo);


}

    if(key=='b' || key=='B'){


    glClear(GL_COLOR_BUFFER_BIT);         			   // Set "clearing"
//   glutIdleFunc(ControlsInfo);
//ControlsInfo();
glutDisplayFunc(firstdisplay);


}



}







 if (isRocketinGalaxy)

 {
         if(key=='p' || key=='P'){

                  paused = true;
//                  break;

glutPostRedisplay();



}else if(key=='o' || key=='O'){

                 paused = false;
                //  break;
//glutPostRedisplay();
//glutPostRedisplay();



}


 }






    }


    if(isRocketCrashed)

    {



    if(key=='r' || key=='R'){


    glClear(GL_COLOR_BUFFER_BIT);         			   // Set "clearing"
//   glutIdleFunc(ControlsInfo);
//ControlsInfo();

glutDisplayFunc(display);


}


    }

    if(key=='h' || key=='H'){


//    glClear(GL_COLOR_BUFFER_BIT);         			   // Set "clearing"
////   glutIdleFunc(ControlsInfo);
////ControlsInfo();
//
//glutDisplayFunc(display);

isSound=!isSound;


}



}




//.................Display Function End
/// Main Function | (Sealed)
int main(int argc, char** argv) {

	glutInit(&argc, argv);                 //Initialize GLUT
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);         // Color Mode
	glutInitWindowPosition(200,100);       // Window Position
    glutInitWindowSize(720, 480);          // Set the window's initial width & height
	glutCreateWindow(" Space Survival"); // Create a window with the given title
	glutDisplayFunc(firstdisplay);              // Register display callback handler for window re-paint
    inttDefaultDisplay();          	           // Set "clearing" or background color
    UpdateFunctions();
    glutMouseFunc(mouse);
    glutKeyboardFunc(keyboard);
            //Set handler functions for drawing, keypresses, and window resizes


    //Call Functions To Start Animation
    //-PlayMusicCustom(BackgroundMusic,true,true); ///Play Music
    //To Control with keyboard
    //sound();
	glutMainLoop();                        // Enter the event-processing loop
	return 0;

}
//..............Main Function End





















