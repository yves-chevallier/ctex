/* Output from p2c 2.00.Oct.15, the Pascal-to-C translator */
/* From input file "tex.p" */


/*4:*/
/*9:*/
/*$C-,A+,D-*/
/*[$C+,D+]*/
/*:9*/

#include <p2c/p2c.h>

#define remainder tex_remainder
#define erstat(f) 0
#define breakin(f, d) ((void)0)


/*6:*/
/*:6*/
/*11:*/

#define memmax          30000
#define memmin          0
#define bufsize         500
#define errorline       72
#define halferrorline   42
#define maxprintline    79
#define stacksize       200
#define maxinopen       6
#define fontmax         75
#define fontmemsize     20000
#define paramsize       60
#define nestsize        40
#define maxstrings      3000
#define stringvacancies  8000
#define poolsize        32000
#define savesize        600
#define triesize        8000
#define trieopsize      500
#define dvibufsize      800
#define filenamesize    40

#define poolname        "tex.pool                                "


/*:11*/

/*18:*/
typedef uchar ASCIIcode;

/*:18*/
/*25:*/
typedef uchar eightbits;

typedef struct alphafile {
  FILE *f;
  FILEBUFNC(f,Char);
  Char name[_FNSIZE];
} alphafile;

typedef struct bytefile {
  FILE *f;
  FILEBUFNC(f,eightbits);
  Char name[_FNSIZE];
} bytefile;

/*:25*/
/*38:*/
typedef short poolpointer;

typedef short strnumber;

typedef uchar packedASCIIcode;

/*:38*/
/*101:*/
typedef long scaled;

typedef long nonnegativeinteger;

typedef char smallnumber;

/*:101*/
/*109:*/
typedef double glueratio;

/*:109*/
/*113:*/
typedef uchar quarterword;

typedef unsigned short halfword;

typedef char twochoices;

typedef char fourchoices;

typedef struct twohalves {
  halfword rh;
  union {
    halfword lh;
    struct {
      quarterword b0, b1;
    } U2;
  } UU;
} twohalves;

typedef struct fourquarters {
  quarterword b0, b1, b2, b3;
} fourquarters;

typedef union memoryword {
  long int_;
  glueratio gr;
  twohalves hh;
  fourquarters qqqq;
} memoryword;

typedef struct wordfile {
  FILE *f;
  FILEBUFNC(f,memoryword);
  Char name[_FNSIZE];
} wordfile;

/*:113*/
/*150:*/
typedef char glueord;

/*:150*/
/*212:*/

typedef struct liststaterecord {
  short modefield;
  halfword headfield, tailfield;
  long pgfield, mlfield;
  memoryword auxfield;
} liststaterecord;

/*:212*/
/*269:*/
typedef char groupcode;

/*:269*/
/*300:*/

typedef struct instaterecord {
  quarterword statefield, indexfield;
  halfword startfield, locfield, limitfield, namefield;
} instaterecord;

/*:300*/
/*548:*/
typedef char internalfontnumber;

typedef short fontindex;

/*:548*/
/*594:*/
typedef short dviindex;

/*:594*/
/*920:*/
typedef short triepointer;

/*:920*/
/*925:*/
typedef short hyphpointer;

/*:925*/


/*13:*/
Static long bad;
/*:13*/
/*20:*/
Static ASCIIcode xord[256];
Static Char xchr[256];
/*:20*/
/*26:*/
Static Char nameoffile[filenamesize];
Static char namelength;
/*:26*/

Static Void make_c_filename(Char *fname)
{
  int len = filenamesize;
  while (len > 0 && nameoffile[len - 1] == ' ')
    len--;
  memcpy(fname, nameoffile, len);
  fname[len] = '\0';
}


/*30:*/
Static ASCIIcode buffer[bufsize + 1];
Static short first;
Static short last;
Static short maxbufstack;
/*:30*/
/*32:*/
Static alphafile termin, termout;
/*:32*/
/*39:*/
Static packedASCIIcode strpool[poolsize + 1];
Static poolpointer strstart[maxstrings + 1];
Static poolpointer poolptr;
Static strnumber strptr;
Static poolpointer initpoolptr;
Static strnumber initstrptr;
/*:39*/
/*50:*/
Static alphafile poolfile;
/*:50*/
/*54:*/
Static alphafile logfile;
Static char selector;
Static char dig[23];
Static long tally;
Static char termoffset;
Static char fileoffset;
Static ASCIIcode trickbuf[errorline + 1];
Static long trickcount, firstcount;
/*:54*/
/*73:*/
Static char interaction;
/*:73*/
/*76:*/
Static boolean deletionsallowed, setboxallowed;
Static char history;
Static short errorcount;
/*:76*/
/*79:*/
Static strnumber helpline[6];
Static char helpptr;
Static boolean useerrhelp;
/*:79*/
/*96:*/
Static long interrupt;
Static boolean OKtointerrupt;
/*:96*/
/*104:*/
Static boolean aritherror;
Static scaled tex_remainder, maxv, maxh, ruleht, ruledp, rulewd;
/*:104*/
/*115:*/
Static halfword tempptr;
/*:115*/
/*116:*/
Static memoryword mem[memmax - memmin + 1];
Static halfword lomemmax, himemmin;
/*:116*/
/*117:*/
Static long varused, dynused;
/*:117*/
/*118:*/
Static halfword avail, memend;
/*:118*/
/*124:*/
Static halfword rover;
/*:124*/
/*165:*/
/*free:packed array[memmin..memmax]of boolean;
wasfree:packed array[memmin..memmax]of boolean;
wasmemend,waslomax,washimin:halfword;panicking:boolean;*/
/*:165*/
/*173:*/
Static long fontinshortdisplay;
/*:173*/
/*181:*/
Static long depththreshold, breadthmax;
/*:181*/
/*213:*/
Static liststaterecord nest[nestsize + 1];
Static char nestptr;
Static char maxneststack;
Static liststaterecord curlist;
Static short shownmode;
/*:213*/
/*246:*/
Static char oldsetting;
Static long systime, sysday, sysmonth, sysyear;
/*:246*/
/*253:*/
Static memoryword eqtb[6106];
Static quarterword xeqlevel[844];
/*:253*/
/*256:*/
Static twohalves hash[2367];
Static halfword hashused;
Static boolean nonewcontrolsequence;
Static long cscount;
/*:256*/
/*271:*/
Static memoryword savestack[savesize + 1];
Static short saveptr;
Static short maxsavestack;
Static quarterword curlevel;
Static groupcode curgroup;
Static short curboundary;
/*:271*/
/*286:*/
Static long magset;
/*:286*/
/*297:*/
Static eightbits curcmd;
Static halfword curchr, curcs, curtok;
/*:297*/
/*301:*/
Static instaterecord inputstack[stacksize + 1];
Static uchar inputptr;
Static uchar maxinstack;
Static instaterecord curinput;
/*:301*/
/*304:*/
Static char inopen;
Static char openparens;
Static alphafile inputfile[maxinopen];
Static long line;
Static long linestack[maxinopen];
/*:304*/
/*305:*/
Static char scannerstatus;
Static halfword warningindex, defref;
/*:305*/
/*308:*/
Static halfword paramstack[paramsize + 1];
Static char paramptr;
Static long maxparamstack;
/*:308*/
/*309:*/
Static long alignstate;
/*:309*/
/*310:*/
Static uchar baseptr;
/*:310*/
/*333:*/
Static halfword parloc, partoken;
/*:333*/
/*361:*/
Static boolean forceeof;
/*:361*/
/*382:*/
Static halfword curmark[5];
/*:382*/
/*387:*/
Static char longstate;
/*:387*/
/*388:*/
Static halfword pstack[9];
/*:388*/
/*410:*/
Static long curval;
Static char curvallevel;
/*:410*/
/*438:*/
Static smallnumber radix;
/*:438*/
/*447:*/
Static glueord curorder;
/*:447*/
/*480:*/
Static alphafile readfile[16];
Static char readopen[17];
/*:480*/
/*489:*/
Static halfword condptr;
Static char iflimit;
Static smallnumber curif;
Static long ifline;
/*:489*/
/*493:*/
Static long skipline;
/*:493*/
/*512:*/
Static strnumber curname, curarea, curext;
/*:512*/
/*513:*/
Static poolpointer areadelimiter, extdelimiter;
/*:513*/
/*520:*/
Static Char TEXformatdefault[20];
/*:520*/
/*527:*/
Static boolean nameinprogress;
Static strnumber jobname;
Static boolean logopened;
/*:527*/
/*532:*/
Static bytefile dvifile;
Static strnumber outputfilename, logname;
/*:532*/
/*539:*/
Static bytefile tfmfile;
/*:539*/
/*549:*/
Static memoryword fontinfo[fontmemsize + 1];
Static fontindex fmemptr;
Static internalfontnumber fontptr;
Static fourquarters fontcheck[fontmax + 1];
Static scaled fontsize[fontmax + 1];
Static scaled fontdsize[fontmax + 1];
Static fontindex fontparams[fontmax + 1];
Static strnumber fontname[fontmax + 1];
Static strnumber fontarea[fontmax + 1];
Static eightbits fontbc[fontmax + 1];
Static eightbits fontec[fontmax + 1];
Static halfword fontglue[fontmax + 1];
Static boolean fontused[fontmax + 1];
Static long hyphenchar[fontmax + 1];
Static long skewchar[fontmax + 1];
Static fontindex bcharlabel[fontmax + 1];
Static short fontbchar[fontmax + 1];
Static short fontfalsebchar[fontmax + 1];
/*:549*/
/*550:*/
Static long charbase[fontmax + 1];
Static long widthbase[fontmax + 1];
Static long heightbase[fontmax + 1];
Static long depthbase[fontmax + 1];
Static long italicbase[fontmax + 1];
Static long ligkernbase[fontmax + 1];
Static long kernbase[fontmax + 1];
Static long extenbase[fontmax + 1];
Static long parambase[fontmax + 1];
/*:550*/
/*555:*/
Static fourquarters nullcharacter;
/*:555*/
/*592:*/
Static long totalpages, maxpush, lastbop, deadcycles;
Static boolean doingleaders;
Static quarterword c, f;
Static halfword g;
Static long lq, lr;
/*:592*/
/*595:*/
Static eightbits dvibuf[dvibufsize + 1];
Static dviindex halfbuf, dvilimit, dviptr;
Static long dvioffset, dvigone;
/*:595*/
/*605:*/
Static halfword downptr, rightptr;
/*:605*/
/*616:*/
Static scaled dvih, dviv, curh, curv, curmu;
Static internalfontnumber dvif;
Static long curs;
/*:616*/
/*646:*/
Static scaled totalstretch[4], totalshrink[4];
Static long lastbadness;
/*:646*/
/*647:*/
Static halfword adjusttail;
/*:647*/
/*661:*/
Static long packbeginline;
/*:661*/
/*684:*/
Static twohalves emptyfield;
Static fourquarters nulldelimiter;
/*:684*/
/*719:*/
Static halfword curmlist;
Static smallnumber curstyle, cursize;
Static boolean mlistpenalties;
/*:719*/
/*724:*/
Static internalfontnumber curf;
Static quarterword curc;
Static fourquarters curi;
/*:724*/
/*764:*/
Static long magicoffset;
/*:764*/
/*770:*/
Static halfword curalign, curspan, curloop, alignptr, curhead, curtail;
/*:770*/
/*814:*/
Static halfword justbox;
/*:814*/
/*821:*/
Static halfword passive, printednode, passnumber;
/*:821*/
/*823:*/
Static scaled activewidth[6];
Static scaled curactivewidth[6];
Static scaled background[6];
Static scaled breakwidth[6];
/*:823*/
/*825:*/
Static boolean noshrinkerroryet;
/*:825*/
/*828:*/
Static halfword curp;
Static boolean secondpass, finalpass;
Static long threshold;
/*:828*/
/*833:*/
Static long minimaldemerits[4];
Static long minimumdemerits;
Static halfword bestplace[4];
Static halfword bestplline[4];
/*:833*/
/*839:*/
Static scaled discwidth, firstwidth, secondwidth, firstindent, secondindent;
/*:839*/
/*847:*/
Static halfword easyline, lastspecialline;
/*:847*/
/*872:*/
Static halfword bestbet;
Static long fewestdemerits;
Static halfword bestline;
Static long actuallooseness, linediff;
/*:872*/
/*892:*/
Static short hc[66];
Static char hn;
Static halfword ha, hb;
Static internalfontnumber hf;
Static short hu[64];
Static long hyfchar;
Static ASCIIcode curlang, initcurlang;
Static long lhyf, rhyf, initlhyf, initrhyf;
Static halfword hyfbchar;
/*:892*/
/*900:*/
Static char hyf[65];
Static halfword initlist;
Static boolean initlig, initlft;
/*:900*/
/*905:*/
Static smallnumber hyphenpassed;
/*:905*/
/*907:*/
Static halfword curl, curr, curq, ligstack;
Static boolean ligaturepresent, lfthit, rthit;
/*:907*/
/*921:*/
Static twohalves trie[triesize + 1];
Static smallnumber hyfdistance[trieopsize];
Static smallnumber hyfnum[trieopsize];
Static quarterword hyfnext[trieopsize];
Static short opstart[256];
/*:921*/
/*926:*/
Static strnumber hyphword[308];
Static halfword hyphlist[308];
Static hyphpointer hyphcount;
/*:926*/
/*943:*/
Static short trieophash[trieopsize + trieopsize + 1];
Static quarterword trieused[256];
Static ASCIIcode trieoplang[trieopsize];
Static quarterword trieopval[trieopsize];
Static short trieopptr;
/*:943*/
/*947:*/
Static packedASCIIcode triec[triesize + 1];
Static quarterword trieo[triesize + 1];
Static triepointer triel[triesize + 1];
Static triepointer trier[triesize + 1];
Static triepointer trieptr;
Static triepointer triehash[triesize + 1];
/*:947*/
/*950:*/
Static uchar trietaken[(triesize + 7) / 8];
Static triepointer triemin[256];
Static triepointer triemax;
Static boolean trienotready;
/*:950*/
/*971:*/
Static scaled bestheightplusdepth, pagemaxdepth, bestsize, lastkern;
/*:971*/
/*980:*/
Static halfword pagetail;
Static char pagecontents;
Static halfword bestpagebreak;
Static long leastpagecost;
/*:980*/
/*982:*/
Static scaled pagesofar[8];
Static halfword lastglue;
Static long lastpenalty, insertpenalties;
/*:982*/
/*989:*/
Static boolean outputactive;
/*:989*/
/*1032:*/
Static internalfontnumber mainf;
Static fourquarters maini, mainj;
Static fontindex maink;
Static halfword mainp;
Static long mains;
Static halfword bchar, falsebchar;
Static boolean cancelboundary, insdisc;
/*:1032*/
/*1074:*/
Static halfword curbox;
/*:1074*/
/*1266:*/
Static halfword aftertoken;
/*:1266*/
/*1281:*/
Static boolean longhelpseen;
/*:1281*/
/*1299:*/
Static strnumber formatident;
/*:1299*/
/*1305:*/
Static wordfile fmtfile;
/*:1305*/
/*1331:*/
Static long readyalready;
/*:1331*/
/*1342:*/
Static alphafile writefile[16];
Static boolean writeopen[18];
/*:1342*/
/*1345:*/
Static halfword writeloc;


/*:1345*/
Static Void initialize()
{
  /*19:*/
  long i;
  /*:19*/
  /*163:*/
  long k;
  /*:163*/
  /*927:*/
  hyphpointer z;

  /*:927*/
  /*8:*/
  /*21:*/
  xchr[32] = ' ';
  xchr[33] = '!';
  xchr[34] = '"';
  xchr[35] = '#';
  xchr[36] = '$';
  xchr[37] = '%';
  xchr[38] = '&';
  xchr[39] = '\'';
  xchr[40] = '(';
  xchr[41] = ')';
  xchr[42] = '*';
  xchr[43] = '+';
  xchr[44] = ',';
  xchr[45] = '-';
  xchr[46] = '.';
  xchr[47] = '/';
  xchr[48] = '0';
  xchr[49] = '1';
  xchr[50] = '2';
  xchr[51] = '3';
  xchr[52] = '4';
  xchr[53] = '5';
  xchr[54] = '6';
  xchr[55] = '7';
  xchr[56] = '8';
  xchr[57] = '9';
  xchr[58] = ':';
  xchr[59] = ';';
  xchr[60] = '<';
  xchr[61] = '=';
  xchr[62] = '>';
  xchr[63] = '?';
  xchr[64] = '@';
  xchr[65] = 'A';
  xchr[66] = 'B';
  xchr[67] = 'C';
  xchr[68] = 'D';
  xchr[69] = 'E';
  xchr[70] = 'F';
  xchr[71] = 'G';
  xchr[72] = 'H';
  xchr[73] = 'I';
  xchr[74] = 'J';
  xchr[75] = 'K';
  xchr[76] = 'L';
  xchr[77] = 'M';
  xchr[78] = 'N';
  xchr[79] = 'O';
  xchr[80] = 'P';
  xchr[81] = 'Q';
  xchr[82] = 'R';
  xchr[83] = 'S';
  xchr[84] = 'T';
  xchr[85] = 'U';
  xchr[86] = 'V';
  xchr[87] = 'W';
  xchr[88] = 'X';
  xchr[89] = 'Y';
  xchr[90] = 'Z';
  xchr[91] = '[';
  xchr[92] = '\\';
  xchr[93] = ']';
  xchr[94] = '^';
  xchr[95] = '_';
  xchr[96] = '`';
  xchr[97] = 'a';
  xchr[98] = 'b';
  xchr[99] = 'c';
  xchr[100] = 'd';
  xchr[101] = 'e';
  xchr[102] = 'f';
  xchr[103] = 'g';
  xchr[104] = 'h';
  xchr[105] = 'i';
  xchr[106] = 'j';
  xchr[107] = 'k';
  xchr[108] = 'l';
  xchr[109] = 'm';
  xchr[110] = 'n';
  xchr[111] = 'o';
  xchr[112] = 'p';
  xchr[113] = 'q';
  xchr[114] = 'r';
  xchr[115] = 's';
  xchr[116] = 't';
  xchr[117] = 'u';
  xchr[118] = 'v';
  xchr[119] = 'w';
  xchr[120] = 'x';
  xchr[121] = 'y';
  xchr[122] = 'z';
  xchr[123] = '{';
  xchr[124] = '|';
  xchr[125] = '}';
  xchr[126] = '~';   /*:21*/
  /*23:*/
  for (i = 0; i <= 31; i++)
    xchr[i] = ' ';
  for (i = 127; i <= 255; i++)
    xchr[i] = ' ';
  /*:23*/
  /*24:*/
  for (i = 0; i <= 255; i++)
    xord[(Char)i] = 127;
  for (i = 128; i <= 255; i++)
    xord[xchr[i]] = i;
  for (i = 0; i <= 126; i++)   /*:24*/
    xord[xchr[i]] = i;
  /*74:*/
  interaction = 3;
  /*:74*/
  /*77:*/
  deletionsallowed = true;
  setboxallowed = true;
  errorcount = 0;
  /*:77*/
  /*80:*/
  helpptr = 0;
  useerrhelp = false;
  /*:80*/
  /*97:*/
  interrupt = 0;
  OKtointerrupt = true;   /*:97*/
  /*166:*/
  /*wasmemend:=memmin;waslomax:=memmin;
washimin:=memmax;panicking:=false;*/
  /*:166*/
  /*215:*/
  nestptr = 0;
  maxneststack = 0;
  curlist.modefield = 1;
  curlist.headfield = 29999;
  curlist.tailfield = 29999;
  curlist.auxfield.int_ = -65536000L;
  curlist.mlfield = 0;
  curlist.pgfield = 0;
  shownmode = 0;
  /*991:*/
  pagecontents = 0;
  pagetail = 29998;
  mem[29998 - memmin].hh.rh = 0;
  lastglue = 65535L;
  lastpenalty = 0;
  lastkern = 0;
  pagesofar[7] = 0;
  pagemaxdepth = 0;   /*:991*/
  /*:215*/
  /*254:*/
  for (k = 0; k <= 843; k++)
    xeqlevel[k] = 1;
  /*:254*/
  /*257:*/
  nonewcontrolsequence = true;
  hash[0].UU.lh = 0;
  hash[0].rh = 0;
  for (k = 1; k <= 2366; k++)   /*:257*/
    hash[k] = hash[0];
  /*272:*/
  saveptr = 0;
  curlevel = 1;
  curgroup = 0;
  curboundary = 0;
  maxsavestack = 0;
  /*:272*/
  /*287:*/
  magset = 0;
  /*:287*/
  /*383:*/
  curmark[0] = 0;
  curmark[1] = 0;
  curmark[2] = 0;
  curmark[3] = 0;
  curmark[4] = 0;   /*:383*/
  /*439:*/
  curval = 0;
  curvallevel = 0;
  radix = 0;
  curorder = 0;
  /*:439*/
  /*481:*/
  for (k = 0; k <= 16; k++)
    readopen[k] = 2;
  /*:481*/
  /*490:*/
  condptr = 0;
  iflimit = 0;
  curif = 0;
  ifline = 0;
  /*:490*/
  /*521:*/
  memcpy(TEXformatdefault, "TeXformats:plain.fmt", 20L);
  /*:521*/
  /*551:*/
  for (k = 0; k <= fontmax; k++)
    fontused[k] = false;
  /*:551*/
  /*556:*/
  nullcharacter.b0 = 0;
  nullcharacter.b1 = 0;
  nullcharacter.b2 = 0;
  nullcharacter.b3 = 0;   /*:556*/
  /*593:*/
  totalpages = 0;
  maxv = 0;
  maxh = 0;
  maxpush = 0;
  lastbop = -1;
  doingleaders = false;
  deadcycles = 0;
  curs = -1;
  /*:593*/
  /*596:*/
  halfbuf = dvibufsize / 2;
  dvilimit = dvibufsize;
  dviptr = 0;
  dvioffset = 0;
  dvigone = 0;   /*:596*/
  /*606:*/
  downptr = 0;
  rightptr = 0;
  /*:606*/
  /*648:*/
  adjusttail = 0;
  lastbadness = 0;
  /*:648*/
  /*662:*/
  packbeginline = 0;
  /*:662*/
  /*685:*/
  emptyfield.rh = 0;
  emptyfield.UU.lh = 0;
  nulldelimiter.b0 = 0;
  nulldelimiter.b1 = 0;
  nulldelimiter.b2 = 0;
  nulldelimiter.b3 = 0;
  /*:685*/
  /*771:*/
  alignptr = 0;
  curalign = 0;
  curspan = 0;
  curloop = 0;
  curhead = 0;
  curtail = 0;   /*:771*/
  /*928:*/
  for (z = 0; z <= 307; z++) {
    hyphword[z] = 0;
    hyphlist[z] = 0;
  }
  hyphcount = 0;   /*:928*/
  /*990:*/
  outputactive = false;
  insertpenalties = 0;   /*:990*/
  /*1033:*/
  ligaturepresent = false;
  cancelboundary = false;
  lfthit = false;
  rthit = false;
  insdisc = false;
  /*:1033*/
  /*1267:*/
  aftertoken = 0;
  /*:1267*/
  /*1282:*/
  longhelpseen = false;
  /*:1282*/
  /*1300:*/
  formatident = 0;
  /*:1300*/
  /*1343:*/
  for (k = 0; k <= 17; k++)
    writeopen[k] = false;
  /*:1343*/
  /*164:*/
  for (k = 1; k <= 19; k++)
    mem[k - memmin].int_ = 0;
  k = 0;
  while (k <= 19) {
    mem[k - memmin].hh.rh = 1;
    mem[k - memmin].hh.UU.U2.b0 = 0;
    mem[k - memmin].hh.UU.U2.b1 = 0;
    k += 4;
  }
  mem[6 - memmin].int_ = 65536L;
  mem[4 - memmin].hh.UU.U2.b0 = 1;
  mem[10 - memmin].int_ = 65536L;
  mem[8 - memmin].hh.UU.U2.b0 = 2;
  mem[14 - memmin].int_ = 65536L;
  mem[12 - memmin].hh.UU.U2.b0 = 1;
  mem[15 - memmin].int_ = 65536L;
  mem[12 - memmin].hh.UU.U2.b1 = 1;
  mem[18 - memmin].int_ = -65536L;
  mem[16 - memmin].hh.UU.U2.b0 = 1;
  rover = 20;
  mem[rover - memmin].hh.rh = 65535L;
  mem[rover - memmin].hh.UU.lh = 1000;
  mem[rover - memmin + 1].hh.UU.lh = rover;
  mem[rover - memmin + 1].hh.rh = rover;
  lomemmax = rover + 1000;
  mem[lomemmax - memmin].hh.rh = 0;
  mem[lomemmax - memmin].hh.UU.lh = 0;
  for (k = 29987; k <= 30000; k++)
    mem[k - memmin] = mem[lomemmax - memmin];
  /*790:*/
  mem[29990 - memmin].hh.UU.lh = 6714;
  /*:790*/
  /*797:*/
  mem[29991 - memmin].hh.rh = 256;
  mem[29991 - memmin].hh.UU.lh = 0;   /*:797*/
  /*820:*/
  mem[29993 - memmin].hh.UU.U2.b0 = 1;
  mem[29994 - memmin].hh.UU.lh = 65535L;
  mem[29993 - memmin].hh.UU.U2.b1 = 0;
  /*:820*/
  /*981:*/
  mem[30000 - memmin].hh.UU.U2.b1 = 255;
  mem[30000 - memmin].hh.UU.U2.b0 = 1;
  mem[30000 - memmin].hh.rh = 30000;   /*:981*/
  /*988:*/
  mem[29998 - memmin].hh.UU.U2.b0 = 10;
  mem[29998 - memmin].hh.UU.U2.b1 = 0;   /*:988*/
  avail = 0;
  memend = 30000;
  himemmin = 29987;
  varused = 20;
  dynused = 14;   /*:164*/
  /*222:*/
  eqtb[2880].hh.UU.U2.b0 = 101;
  eqtb[2880].hh.rh = 0;
  eqtb[2880].hh.UU.U2.b1 = 0;
  for (k = 0; k <= 2879; k++)   /*:222*/
    eqtb[k] = eqtb[2880];
  /*228:*/
  eqtb[2881].hh.rh = 0;
  eqtb[2881].hh.UU.U2.b1 = 1;
  eqtb[2881].hh.UU.U2.b0 = 117;
  for (k = 2882; k <= 3410; k++)
    eqtb[k] = eqtb[2881];
  mem[-memmin].hh.rh += 530;   /*:228*/
  /*232:*/
  eqtb[3411].hh.rh = 0;
  eqtb[3411].hh.UU.U2.b0 = 118;
  eqtb[3411].hh.UU.U2.b1 = 1;
  for (k = 3412; k <= 3676; k++)
    eqtb[k] = eqtb[2880];
  eqtb[3677].hh.rh = 0;
  eqtb[3677].hh.UU.U2.b0 = 119;
  eqtb[3677].hh.UU.U2.b1 = 1;
  for (k = 3678; k <= 3932; k++)
    eqtb[k] = eqtb[3677];
  eqtb[3933].hh.rh = 0;
  eqtb[3933].hh.UU.U2.b0 = 120;
  eqtb[3933].hh.UU.U2.b1 = 1;
  for (k = 3934; k <= 3981; k++)
    eqtb[k] = eqtb[3933];
  eqtb[3982].hh.rh = 0;
  eqtb[3982].hh.UU.U2.b0 = 120;
  eqtb[3982].hh.UU.U2.b1 = 1;
  for (k = 3983; k <= 5261; k++)
    eqtb[k] = eqtb[3982];
  for (k = 0; k <= 255; k++) {
    eqtb[k+3982].hh.rh = 12;
    eqtb[k+5006].hh.rh = k;
    eqtb[k+4750].hh.rh = 1000;
  }
  eqtb[3995].hh.rh = 5;
  eqtb[4014].hh.rh = 10;
  eqtb[4074].hh.rh = 0;
  eqtb[4019].hh.rh = 14;
  eqtb[4109].hh.rh = 15;
  eqtb[3982].hh.rh = 9;
  for (k = 48; k <= 57; k++)
    eqtb[k+5006].hh.rh = k + 28672;
  for (k = 65; k <= 90; k++) {
    eqtb[k+3982].hh.rh = 11;
    eqtb[k+4014].hh.rh = 11;
    eqtb[k+5006].hh.rh = k + 28928;
    eqtb[k+5038].hh.rh = k + 28960;
    eqtb[k+4238].hh.rh = k + 32;
    eqtb[k+4270].hh.rh = k + 32;
    eqtb[k+4494].hh.rh = k;
    eqtb[k+4526].hh.rh = k;
    eqtb[k+4750].hh.rh = 999;
  }
  /*:232*/
  /*240:*/
  for (k = 5262; k <= 5572; k++)
    eqtb[k].int_ = 0;
  eqtb[5279].int_ = 1000;
  eqtb[5263].int_ = 10000;
  eqtb[5303].int_ = 1;
  eqtb[5302].int_ = 25;
  eqtb[5307].int_ = 92;
  eqtb[5310].int_ = 13;
  for (k = 5573; k <= 5828; k++)
    eqtb[k].int_ = -1;
  eqtb[5619].int_ = 0;
  /*:240*/
  /*250:*/
  for (k = 5829; k <= 6105; k++)
    eqtb[k].int_ = 0;
  /*:250*/
  /*258:*/
  hashused = 2614;
  cscount = 0;
  eqtb[2622].hh.UU.U2.b0 = 116;
  hash[2109].rh = 502;   /*:258*/
  /*552:*/
  fontptr = 0;
  fmemptr = 7;
  fontname[0] = 801;
  fontarea[0] = 338;
  hyphenchar[0] = 45;
  skewchar[0] = -1;
  bcharlabel[0] = 0;
  fontbchar[0] = 256;
  fontfalsebchar[0] = 256;
  fontbc[0] = 1;
  fontec[0] = 0;
  fontsize[0] = 0;
  fontdsize[0] = 0;
  charbase[0] = 0;
  widthbase[0] = 0;
  heightbase[0] = 0;
  depthbase[0] = 0;
  italicbase[0] = 0;
  ligkernbase[0] = 0;
  kernbase[0] = 0;
  extenbase[0] = 0;
  fontglue[0] = 0;
  fontparams[0] = 7;
  parambase[0] = -1;
  for (k = 0; k <= 6; k++)
    fontinfo[k].int_ = 0;
  /*:552*/
  /*946:*/
  for (k = -trieopsize; k <= trieopsize; k++)
    trieophash[k + trieopsize] = 0;
  for (k = 0; k <= 255; k++)
    trieused[k] = 0;
  trieopptr = 0;
  /*:946*/
  /*951:*/
  trienotready = true;
  triel[0] = 0;
  triec[0] = 0;
  trieptr = 0;
  /*:951*/
  /*1216:*/
  hash[2100].rh = 1190;
  /*:1216*/
  /*1301:*/
  formatident = 1257;
  /*:1301*/
  /*1369:*/
  hash[2108].rh = 1296;
  eqtb[2621].hh.UU.U2.b1 = 1;
  eqtb[2621].hh.UU.U2.b0 = 113;
  eqtb[2621].hh.rh = 0;   /*:1369*/
  /*:8*/
}


/*57:*/
Static Void println()
{
  switch (selector) {

  case 19:
    putc('\n', termout.f);
    putc('\n', logfile.f);
    termoffset = 0;
    fileoffset = 0;
    break;

  case 18:
    putc('\n', logfile.f);
    fileoffset = 0;
    break;

  case 17:
    putc('\n', termout.f);
    termoffset = 0;
    break;

  case 16:
  case 20:
  case 21:
    /* blank case */
    break;

  default:
    putc('\n', writefile[selector].f);
    break;
  }
}


/*:57*/
/*58:*/
Static Void printchar(s)
ASCIIcode s;
{   /*244:*/
  if (s == eqtb[5311].int_) {   /*:244*/
    if (selector < 20) {
      println();
      goto _L10;
    }
  }
  switch (selector) {

  case 19:
    fwrite(&xchr[s], 1, 1, termout.f);
    fwrite(&xchr[s], 1, 1, logfile.f);
    termoffset++;
    fileoffset++;
    if (termoffset == maxprintline) {
      putc('\n', termout.f);
      termoffset = 0;
    }
    if (fileoffset == maxprintline) {
      putc('\n', logfile.f);
      fileoffset = 0;
    }
    break;

  case 18:
    fwrite(&xchr[s], 1, 1, logfile.f);
    fileoffset++;
    if (fileoffset == maxprintline)
      println();
    break;

  case 17:
    fwrite(&xchr[s], 1, 1, termout.f);
    termoffset++;
    if (termoffset == maxprintline)
      println();
    break;

  case 16:
    /* blank case */
    break;

  case 20:
    if (tally < trickcount)
      trickbuf[tally % errorline] = s;
    break;

  case 21:
    if (poolptr < poolsize) {
      strpool[poolptr] = s;
      poolptr++;
    }
    break;

  default:
    fwrite(&xchr[s], 1, 1, writefile[selector].f);
    break;
  }
  tally++;
_L10: ;
}


/*:58*/
/*59:*/
Static Void print(s)
long s;
{
  poolpointer j;
  long nl;

  if (s >= strptr)
    s = 259;
  else if (s < 256) {
    if (s >= 0) {
      if (selector > 20) {
	printchar((int)s);
	goto _L10;
      }
      if (s == eqtb[5311].int_) {   /*244:*/
	if (selector < 20) {
	  println();
	  goto _L10;
	}
      }
      /*:244*/
      nl = eqtb[5311].int_;
      eqtb[5311].int_ = -1;
      j = strstart[s];
      while (j < strstart[s+1]) {
	printchar(strpool[j]);
	j++;
      }
      eqtb[5311].int_ = nl;
      goto _L10;
    }
    s = 259;
  }
  j = strstart[s];
  while (j < strstart[s+1]) {
    printchar(strpool[j]);
    j++;
  }
_L10: ;
}


/*:59*/
/*60:*/
Static Void slowprint(s)
long s;
{
  poolpointer j;

  if (s >= strptr || s < 256) {
    print(s);
    return;
  }
  j = strstart[s];
  while (j < strstart[s+1]) {
    print((long)strpool[j]);
    j++;
  }
}


/*:60*/
/*62:*/
Static Void printnl(s)
strnumber s;
{
  if (termoffset > 0 && (selector & 1) || fileoffset > 0 && selector >= 18)
    println();
  print((long)s);
}


/*:62*/
/*63:*/
Static Void printesc(s)
strnumber s;
{   /*243:*/
  long c;

  c = eqtb[5307].int_;   /*:243*/
  if (c >= 0) {
    if (c < 256)
      print(c);
  }
  slowprint((long)s);
}


/*:63*/
/*64:*/
Static Void printthedigs(k)
eightbits k;
{
  while (k > 0) {
    k--;
    if (dig[k] < 10)
      printchar(dig[k] + 48);
    else
      printchar(dig[k] + 55);
  }
}


/*:64*/
/*65:*/
Static Void printint(n)
long n;
{
  char k = 0;
  long m;

  if (n < 0) {
    printchar(45);
    if (n > -100000000L)
      n = -n;
    else {
      m = -n - 1;
      n = m / 10;
      m = m % 10 + 1;
      k = 1;
      if (m < 10)
	dig[0] = m;
      else {
	dig[0] = 0;
	n++;
      }
    }
  }
  do {
    dig[k] = n % 10;
    n /= 10;
    k++;
  } while (n != 0);
  printthedigs(k);
}


/*:65*/
/*262:*/
Static Void printcs(p)
long p;
{
  if (p < 514) {
    if (p >= 257) {
      if (p == 513) {
	printesc(504);
	printesc(505);
	printchar(32);
	return;
      }
      printesc((int)(p - 257));
      if (eqtb[p+3725].hh.rh == 11)
	printchar(32);
      return;
    }
    if (p < 1)
      printesc(506);
    else
      print(p - 1);
    return;
  }
  if (p >= 2881) {
    printesc(506);
    return;
  }
  if (hash[p-514].rh >= strptr)
    printesc(507);
  else {
    printesc(hash[p-514].rh);
    printchar(32);
  }
}


/*:262*/
/*263:*/
Static Void sprintcs(p)
halfword p;
{
  if (p >= 514) {
    printesc(hash[p-514].rh);
    return;
  }
  if (p < 257) {
    print(p - 1L);
    return;
  }
  if (p < 513)
    printesc(p - 257);
  else {
    printesc(504);
    printesc(505);
  }
}


/*:263*/
/*518:*/
Static Void printfilename(n, a, e)
long n, a, e;
{
  slowprint(a);
  slowprint(n);
  slowprint(e);
}


/*:518*/
/*699:*/
Static Void printsize(s)
long s;
{
  if (s == 0) {
    printesc(412);
    return;
  }
  if (s == 16)
    printesc(413);
  else
    printesc(414);
}


/*:699*/
/*1355:*/
Static Void printwritewhatsit(s, p)
strnumber s;
halfword p;
{
  printesc(s);
  if (mem[p - memmin + 1].hh.UU.lh < 16) {
    printint((long)mem[p - memmin + 1].hh.UU.lh);
    return;
  }
  if (mem[p - memmin + 1].hh.UU.lh == 16)
    printchar(42);
  else
    printchar(45);
}


/*:1355*/
/*78:*/
Static Void normalizeselector PV();

Static Void gettoken PV();

Static Void terminput PV();

Static Void showcontext PV();

Static Void beginfilereading PV();

Static Void openlogfile PV();

Static Void closefilesandterminate PV();

Static Void clearforerrorprompt PV();

Static Void giveerrhelp PV();

Static jmp_buf _JL9998;


/*procedure debughelp;forward;*/
/*:78*/
/*81:*/
Static Void jumpout()
{
  longjmp(_JL9998, 1);
}


/*:81*/
/*82:*/
Static Void error()
{
  ASCIIcode c;
  long s1, s2, s3, s4;

  if (history < 2)
    history = 2;
  printchar(46);
  showcontext();
  if (interaction == 3) {   /*83:*/
    while (true) {   /*:83*/
_L22:
      if (interaction != 3)
	goto _L10;
      clearforerrorprompt();
      print(264L);
      terminput();
      if (last == first)
	goto _L10;
      c = buffer[first];
      if (c >= 97)
	c -= 32;
      /*84:*/
      switch (c) {

      case 48:
      case 49:
      case 50:
      case 51:
      case 52:
      case 53:
      case 54:
      case 55:
      case 56:
      case 57:   /*68:begin debughelp;goto 22;end;*/
	if (deletionsallowed) {   /*:88*/
	  /*88:*/
	  s1 = curtok;
	  s2 = curcmd;
	  s3 = curchr;
	  s4 = alignstate;
	  alignstate = 1000000L;
	  OKtointerrupt = false;
	  if (last > first + 1 && buffer[first+1] >= 48 &&
	      buffer[first+1] <= 57)
	    c = c * 10 + buffer[first+1] - 528;
	  else
	    c -= 48;
	  while (c > 0) {
	    gettoken();
	    c--;
	  }
	  curtok = s1;
	  curcmd = s2;
	  curchr = s3;
	  alignstate = s4;
	  OKtointerrupt = true;
	  helpptr = 2;
	  helpline[1] = 279;
	  helpline[0] = 280;
	  showcontext();
	  goto _L22;
	}
	break;

      case 69:
	if (baseptr > 0) {
	  if (inputstack[baseptr].namefield >= 256) {
	    printnl(265);
	    slowprint((long)inputstack[baseptr].namefield);
	    print(266L);
	    printint(line);
	    interaction = 2;
	    jumpout();
	  }
	}
	break;

      case 72:   /*89:*/
	if (useerrhelp) {
	  giveerrhelp();
	  useerrhelp = false;
	} else {
	  if (helpptr == 0) {
	    helpptr = 2;
	    helpline[1] = 281;
	    helpline[0] = 282;
	  }
	  do {
	    helpptr--;
	    print((long)helpline[helpptr]);
	    println();
	  } while (helpptr != 0);
	}
	helpptr = 4;
	helpline[3] = 283;
	helpline[2] = 282;
	helpline[1] = 284;
	helpline[0] = 285;
	goto _L22;
	break;
	/*:89*/

      case 73:   /*87:*/
	beginfilereading();
	if (last > first + 1) {
	  curinput.locfield = first + 1;
	  buffer[first] = 32;
	} else {
	  print(278L);
	  terminput();
	  curinput.locfield = first;
	}
	first = last;
	curinput.limitfield = last - 1;
	goto _L10;
	break;
	/*:87*/

      case 81:
      case 82:
      case 83:   /*86:*/
	errorcount = 0;
	interaction = c - 81;
	print(273L);
	switch (c) {

	case 81:
	  printesc(274);
	  selector--;
	  break;

	case 82:
	  printesc(275);
	  break;

	case 83:
	  printesc(276);
	  break;
	}
	print(277L);
	println();
	fflush(termout.f);
	P_ioresult = 0;
	goto _L10;
	break;
	/*:86*/

      case 88:
	interaction = 2;
	jumpout();
	break;
      }
      /*85:*/
      print(267L);
      printnl(268);
      printnl(269);
      if (baseptr > 0) {
	if (inputstack[baseptr].namefield >= 256)
	  print(270L);
      }
      if (deletionsallowed)
	printnl(271);
      printnl(272);   /*:85*/
      /*:84*/
    }
  }
  errorcount++;
  if (errorcount == 100) {
    printnl(263);
    history = 3;
    jumpout();
  }
  /*90:*/
  if (interaction > 0)
    selector--;
  if (useerrhelp) {
    println();
    giveerrhelp();
  } else {
    while (helpptr > 0) {
      helpptr--;
      printnl(helpline[helpptr]);
    }
  }
  println();
  if (interaction > 0)   /*:90*/
    selector++;
  println();
_L10: ;
}


/*:82*/
/*93:*/
Static Void fatalerror(s)
strnumber s;
{
  normalizeselector();
  printnl(262);
  print(287L);
  helpptr = 1;
  helpline[0] = s;
  if (interaction == 3)
    interaction = 2;
  if (logopened)
    error();
  /*if interaction>0 then debughelp;*/
  history = 3;
  jumpout();
}


/*:93*/
/*94:*/
Static Void overflow(s, n)
strnumber s;
long n;
{
  normalizeselector();
  printnl(262);
  print(288L);
  print((long)s);
  printchar(61);
  printint(n);
  printchar(93);
  helpptr = 2;
  helpline[1] = 289;
  helpline[0] = 290;
  if (interaction == 3)
    interaction = 2;
  if (logopened)
    error();
  /*if interaction>0 then debughelp;*/
  history = 3;
  jumpout();
}


/*:94*/
/*95:*/
Static Void confusion(s)
strnumber s;
{
  normalizeselector();
  if (history < 2) {
    printnl(262);
    print(291L);
    print((long)s);
    printchar(41);
    helpptr = 1;
    helpline[0] = 292;
  } else {
    printnl(262);
    print(293L);
    helpptr = 2;
    helpline[1] = 294;
    helpline[0] = 295;
  }
  if (interaction == 3)
    interaction = 2;
  if (logopened)
    error();
  /*if interaction>0 then debughelp;*/
  history = 3;
  jumpout();
}


/*:95*/
/*:4*/
/*27:*/
Static boolean aopenin(f)
alphafile *f;
{
  Char fname[filenamesize + 1];

  make_c_filename(fname);
  snprintf(f->name, sizeof(f->name), "%s", fname);
/* p2c: tex.p, line 434: Note: Ignoring option string "/O" in open [183] */
  if (f->f != NULL)
    f->f = freopen(fname, "rb", f->f);
  else
    f->f = fopen(fname, "rb");
  if (f->f == NULL)
    return false;
  RESETBUF(f->f, Char);
  return (erstat(*f) == 0);
/* p2c: tex.p, line 434: Warning: Symbol 'ERSTAT' is not defined [221] */
}


Static boolean aopenout(f)
alphafile *f;
{
  Char fname[filenamesize + 1];

  make_c_filename(fname);
  snprintf(f->name, sizeof(f->name), "%s", fname);
/* p2c: tex.p, line 436: Note: Ignoring option string "/O" in open [183] */
  if (f->f != NULL)
    f->f = freopen(fname, "wb", f->f);
  else
    f->f = fopen(fname, "wb");
  if (f->f == NULL)
    _EscIO2(FileNotFound, f->name);
  SETUPBUF(f->f, Char);
  return (erstat(*f) == 0);
/* p2c: tex.p, line 436: Warning: Symbol 'ERSTAT' is not defined [221] */
}


Static boolean bopenin(f)
bytefile *f;
{
  Char fname[filenamesize + 1];

  make_c_filename(fname);
  snprintf(f->name, sizeof(f->name), "%s", fname);
/* p2c: tex.p, line 437: Note: Ignoring option string "/O" in open [183] */
  if (f->f != NULL)
    f->f = freopen(fname, "rb", f->f);
  else
    f->f = fopen(fname, "rb");
  if (f->f == NULL)
    return false;
  RESETBUF(f->f, eightbits);
  return (erstat(*f) == 0);
/* p2c: tex.p, line 438: Warning: Symbol 'ERSTAT' is not defined [221] */
}


Static boolean bopenout(f)
bytefile *f;
{
  Char fname[filenamesize + 1];

  make_c_filename(fname);
  snprintf(f->name, sizeof(f->name), "%s", fname);
/* p2c: tex.p, line 439: Note: Ignoring option string "/O" in open [183] */
  if (f->f != NULL)
    f->f = freopen(fname, "wb", f->f);
  else
    f->f = fopen(fname, "wb");
  if (f->f == NULL)
    _EscIO2(FileNotFound, f->name);
  SETUPBUF(f->f, eightbits);
  return (erstat(*f) == 0);
/* p2c: tex.p, line 439: Warning: Symbol 'ERSTAT' is not defined [221] */
}


Static boolean wopenin(f)
wordfile *f;
{
  Char fname[filenamesize + 1];

  make_c_filename(fname);
  snprintf(f->name, sizeof(f->name), "%s", fname);
/* p2c: tex.p, line 440: Note: Ignoring option string "/O" in open [183] */
  if (f->f != NULL)
    f->f = freopen(fname, "rb", f->f);
  else
    f->f = fopen(fname, "rb");
  if (f->f == NULL)
    return false;
  RESETBUF(f->f, memoryword);
  return (erstat(*f) == 0);
/* p2c: tex.p, line 441: Warning: Symbol 'ERSTAT' is not defined [221] */
}


Static boolean wopenout(f)
wordfile *f;
{
  Char fname[filenamesize + 1];

  make_c_filename(fname);
  snprintf(f->name, sizeof(f->name), "%s", fname);
/* p2c: tex.p, line 442: Note: Ignoring option string "/O" in open [183] */
  if (f->f != NULL)
    f->f = freopen(fname, "wb", f->f);
  else
    f->f = fopen(fname, "wb");
  if (f->f == NULL)
    _EscIO2(FileNotFound, f->name);
  SETUPBUF(f->f, memoryword);
  return (erstat(*f) == 0);
/* p2c: tex.p, line 442: Warning: Symbol 'ERSTAT' is not defined [221] */
}


/*:27*/
/*28:*/
Static Void aclose(f)
alphafile *f;
{
  if (f->f != NULL)
    fclose(f->f);
  f->f = NULL;
}


Static Void bclose(f)
bytefile *f;
{
  if (f->f != NULL)
    fclose(f->f);
  f->f = NULL;
}


Static Void wclose(f)
wordfile *f;
{
  if (f->f != NULL)
    fclose(f->f);
  f->f = NULL;
}


Static jmp_buf _JL9999;


/*:28*/
/*31:*/
Static boolean inputln(f, bypasseoln)
alphafile *f;
boolean bypasseoln;
{
  short lastnonblank;
  static int term_fallback = 2;
  static const char *fallback_lines[] = { "\\dump", "\\end" };

  if (bypasseoln) {
    if (!BUFEOF(f->f))
      getc(f->f);
  }
  last = first;
  if (BUFEOF(f->f)) {
    if (f == &termin && term_fallback > 0 && formatident == 0) {
      const char *line = fallback_lines[2 - term_fallback];
      short len = strlen(line);
      if (len >= bufsize - 1)
	len = bufsize - 2;
      memcpy(&buffer[first], line, len);
      buffer[first + len] = ' ';
      last = first + len;
      term_fallback--;
      return true;
    }
    return false;
  }
  else {
    lastnonblank = first;
    while (!P_eoln(f->f)) {
      if (last >= maxbufstack) {
	maxbufstack = last + 1;
	if (maxbufstack == bufsize) {   /*35:*/
	  if (formatident == 0) {
	    fprintf(termout.f, "Buffer size exceeded!\n");
	    longjmp(_JL9999, 1);
	  } else {
	    curinput.locfield = first;
	    curinput.limitfield = last - 1;
	    overflow(256, (long)bufsize);
	  }
	}
      }
      /*:35*/
      buffer[last] = xord[P_peek(f->f)];
      getc(f->f);
      last++;
      if (buffer[last-1] != 32)
	lastnonblank = last;
    }
    last = lastnonblank;
    return true;
  }
}


/*:31*/
/*37:*/
Static boolean initterminal()
{
  boolean Result;
  Char TEMP;
  char linebuf[bufsize];
  const char *line = "\\input sampl";
  int i;

  for (i = 1; i < P_argc; i++) {
    if (P_argv[i][0] != '-') {
      /* if user passed a bare filename, wrap it in \input */
      if (P_argv[i][0] == '\\')
	line = P_argv[i];
      else {
	size_t n = strlen(P_argv[i]);
	if (n + 7 >= sizeof(linebuf))
	  n = sizeof(linebuf) - 8;
	memcpy(linebuf, "\\input ", 7);
	memcpy(linebuf + 7, P_argv[i], n);
	linebuf[7 + n] = '\0';
	line = linebuf;
      }
      break;
    }
  }
  last = strlen(line);
  if (last >= bufsize - 1)
    last = bufsize - 2;
  memcpy(&buffer[1], line, last);
  buffer[last + 1] = 32;
  last++;
  curinput.locfield = 1;
  return true;

  /* Feed an initial line so we can run non-interactively. */
}


/*:37*/
/*43:*/
Static strnumber makestring()
{
  if (strptr == maxstrings)
    overflow(258, (long)(maxstrings - initstrptr));
  strptr++;
  strstart[strptr] = poolptr;
  return (strptr - 1);
}


/*:43*/
/*45:*/
Static boolean streqbuf(s, k)
strnumber s;
long k;
{
  poolpointer j;
  boolean result;

  j = strstart[s];
  while (j < strstart[s+1]) {
    if (strpool[j] != buffer[k]) {
      result = false;
      goto _L45;
    }
    j++;
    k++;
  }
  result = true;
_L45:
  return result;
}


/*:45*/
/*46:*/
Static boolean streqstr(s, t)
strnumber s, t;
{
  poolpointer j, k;
  boolean result = false;

  if (strstart[s+1] - strstart[s] != strstart[t+1] - strstart[t])
    goto _L45;
  j = strstart[s];
  k = strstart[t];
  while (j < strstart[s+1]) {
    if (strpool[j] != strpool[k])
      goto _L45;
    j++;
    k++;
  }
  result = true;
_L45:
  return result;
}


/*:46*/
/*47:*/
Static boolean getstringsstarted()
{
  boolean Result;
  uchar k, l;
  Char m, n;
  strnumber g;
  long a;
  boolean c = false;
  short TEMP;

  poolptr = 0;
  strptr = 0;
  strstart[0] = 0;
  /*48:*/
  for (TEMP = 0; TEMP <= 255; TEMP++) {   /*:48*/
    k = TEMP;   /*51:*/
    if (k < 32 || k > 126) {
      /*49:*/
      /*:49*/
      strpool[poolptr] = 94;
      poolptr++;
      strpool[poolptr] = 94;
      poolptr++;
      if (k < 64) {
	strpool[poolptr] = k + 64;
	poolptr++;
      } else if (k < 128) {
	strpool[poolptr] = k - 64;
	poolptr++;
      } else {
	l = k / 16;
	if (l < 10) {
	  strpool[poolptr] = l + 48;
	  poolptr++;
	} else {
	  strpool[poolptr] = l + 87;
	  poolptr++;
	}
	l = k & 15;
	if (l < 10) {
	  strpool[poolptr] = l + 48;
	  poolptr++;
	} else {
	  strpool[poolptr] = l + 87;
	  poolptr++;
	}
      }
    } else {
      strpool[poolptr] = k;
      poolptr++;
    }
    g = makestring();
  }
  memcpy(nameoffile, poolname, (long)filenamesize);
  if (!aopenin(&poolfile)) {
    fprintf(termout.f, "! I can't read TEX.POOL.\n");
    aclose(&poolfile);
    Result = false;
    goto _L10;
  }
  do {   /*52:*/
    if (BUFEOF(poolfile.f)) {
      fprintf(termout.f, "! TEX.POOL has no check sum.\n");
      aclose(&poolfile);
      Result = false;
      goto _L10;
    }
    fread(&m, 1, 1, poolfile.f);
    fread(&n, 1, 1, poolfile.f);
    if (m == '*') {   /*53:*/
      a = 0;
      k = 1;
      while (true) {
	if (xord[n] < 48 || xord[n] > 57) {
	  fprintf(termout.f,
		  "! TEX.POOL check sum doesn't have nine digits.\n");
	  aclose(&poolfile);
	  Result = false;
	  goto _L10;
	}
	a = a * 10 + xord[n] - 48;
	if (k == 9)
	  goto _L30;
	k++;
	fread(&n, 1, 1, poolfile.f);
      }
_L30:
      if (a != 504454778L) {
	fprintf(termout.f, "! TEX.POOL doesn't match; TANGLE me again.\n");
	aclose(&poolfile);
	Result = false;
	goto _L10;
      }
      c = true;
    }
    /*:53*/
    else {
      if (xord[m] < 48 || xord[m] > 57 || xord[n] < 48 || xord[n] > 57) {
	fprintf(termout.f, "! TEX.POOL line doesn't begin with two digits.\n");
	aclose(&poolfile);
	Result = false;
	goto _L10;
      }
      l = xord[m] * 10 + xord[n] - 528;
      if (poolptr + l + stringvacancies > poolsize) {
	fprintf(termout.f, "! You have to increase POOLSIZE.\n");
	aclose(&poolfile);
	Result = false;
	goto _L10;
      }
      for (k = 1; k <= l; k++) {
	if (P_eoln(poolfile.f))
	  m = ' ';
	else
	  fread(&m, 1, 1, poolfile.f);
	strpool[poolptr] = xord[m];
	poolptr++;
      }
      fscanf(poolfile.f, "%*[^\n]");
      getc(poolfile.f);
      g = makestring();
    }
  } while (!c);
  /*:52*/
  aclose(&poolfile);
  Result = true;
  /*:51*/
_L10:
  return Result;
}


/*:47*/
/*66:*/
Static Void printtwo(n)
long n;
{
  n = labs(n) % 100;
  printchar((int)(n / 10 + 48));
  printchar((int)(n % 10 + 48));
}


/*:66*/
/*67:*/
Static Void printhex(n)
long n;
{
  char k = 0;

  printchar(34);
  do {
    dig[k] = n & 15;
    n /= 16;
    k++;
  } while (n != 0);
  printthedigs(k);
}


/*:67*/
/*69:*/
Static Void printromanint(n)
long n;
{
  poolpointer j, k;
  nonnegativeinteger u;
  nonnegativeinteger v = 1000;

  j = strstart[260];
  while (true) {
    while (n >= v) {
      printchar(strpool[j]);
      n -= v;
    }
    if (n <= 0)
      goto _L10;
    k = j + 2;
    u = v / (strpool[k-1] - 48);
    if (strpool[k-1] == 50) {
      k += 2;
      u /= strpool[k-1] - 48;
    }
    if (n + u >= v) {
      printchar(strpool[k]);
      n += u;
    } else {
      j += 2;
      v /= strpool[j-1] - 48;
    }
  }
_L10: ;
}


/*:69*/
/*70:*/
Static Void printcurrentstring()
{
  poolpointer j;

  j = strstart[strptr];
  while (j < poolptr) {
    printchar(strpool[j]);
    j++;
  }
}


/*:70*/
/*71:*/
Static Void terminput()
{
  short k, FORLIM;

  fflush(termout.f);
  P_ioresult = 0;
  if (!inputln(&termin, true))
    fatalerror(261);
  termoffset = 0;
  selector--;
  if (last != first) {
    FORLIM = last;
    for (k = first; k <= FORLIM - 1; k++)
      print((long)buffer[k]);
  }
  println();
  selector++;
}


/*:71*/
/*91:*/
Static Void interror(n)
long n;
{
  print(286L);
  printint(n);
  printchar(41);
  error();
}


/*:91*/
/*92:*/
Static Void normalizeselector()
{
  if (logopened)
    selector = 19;
  else
    selector = 17;
  if (jobname == 0)
    openlogfile();
  if (interaction == 0)
    selector--;
}


/*:92*/
/*98:*/
Static Void pauseforinstructions()
{
  if (!OKtointerrupt)
    return;
  interaction = 3;
  if (selector == 18 || selector == 16)
    selector++;
  printnl(262);
  print(296L);
  helpptr = 3;
  helpline[2] = 297;
  helpline[1] = 298;
  helpline[0] = 299;
  deletionsallowed = false;
  error();
  deletionsallowed = true;
  interrupt = 0;
}


/*:98*/
/*100:*/
Static long half(x)
long x;
{
  if (x & 1)
    return ((x + 1) / 2);
  else
    return (x / 2);
}


/*:100*/
/*102:*/
Static scaled rounddecimals(k)
smallnumber k;
{
  long a = 0;

  while (k > 0) {
    k--;
    a = (a + dig[k] * 131072L) / 10;
  }
  return ((a + 1) / 2);
}


/*:102*/
/*103:*/
Static Void printscaled(s)
scaled s;
{
  scaled delta = 10;

  if (s < 0) {
    printchar(45);
    s = -s;
  }
  printint(s / 65536L);
  printchar(46);
  s = s % 65536L * 10 + 5;
  do {
    if (delta > 65536L)
      s -= 17232;
    printchar((int)(s / 65536L + 48));
    s = s % 65536L * 10;
    delta *= 10;
  } while (s > delta);
}


/*:103*/
/*105:*/
Static scaled multandadd(n, x, y, maxanswer)
long n;
scaled x, y, maxanswer;
{
  if (n < 0) {
    x = -x;
    n = -n;
  }
  if (n == 0)
    return y;
  else if (x <= (maxanswer - y) / n && -x <= (maxanswer + y) / n)
    return (n * x + y);
  else {
    aritherror = true;
    return 0;
  }
}


/*:105*/
/*106:*/
Static scaled xovern(x, n)
scaled x;
long n;
{
  long Result;
  boolean negative = false;

  if (n == 0) {
    aritherror = true;
    Result = 0;
    tex_remainder = x;
  } else {
    if (n < 0) {
      x = -x;
      n = -n;
      negative = true;
    }
    if (x >= 0) {
      Result = x / n;
      tex_remainder = x % n;
    } else {
      Result = -(-x / n);
      tex_remainder = -(-x % n);
/* p2c: tex.p, line 572:
 * Note: Using % for possibly-negative arguments [317] */
    }
  }
  if (negative)
    tex_remainder = -tex_remainder;
  return Result;
}


/*:106*/
/*107:*/
Static scaled xnoverd(x, n, d)
scaled x;
long n, d;
{
  long Result;
  boolean positive;
  nonnegativeinteger t, u, v;

  if (x >= 0)
    positive = true;
  else {
    x = -x;
    positive = false;
  }
  t = x % 32768L * n;
  u = x / 32768L * n + t / 32768L;
  v = u % d * 32768L + t % 32768L;
  if (u / d >= 32768L)
    aritherror = true;
  else
    u = u / d * 32768L + v / d;
  if (positive) {
    Result = u;
    tex_remainder = v % d;
  } else {
    Result = -u;
    tex_remainder = -(v % d);
  }
  return Result;
}


/*:107*/
/*108:*/
Static halfword badness(t, s)
scaled t, s;
{
  long r;

  if (t == 0)
    return 0;
  else if (s <= 0)
    return 10000;
  else {
    if (t <= 7230584L)
      r = t * 297 / s;
    else if (s >= 1663497L)
      r = t / (s / 297);
    else
      r = t;
    if (r > 1290)
      return 10000;
    else
      return ((r * r * r + 131072L) / 262144L);
  }
}


/*:108*/
/*114:*/
/*procedure printword(w:memoryword);
begin printint(w.int);printchar(32);printscaled(w.int);printchar(32);
printscaled(round(65536*w.gr));println;printint(w.hh.lh);printchar(61);
printint(w.hh.b0);printchar(58);printint(w.hh.b1);printchar(59);
printint(w.hh.rh);printchar(32);printint(w.qqqq.b0);printchar(58);
printint(w.qqqq.b1);printchar(58);printint(w.qqqq.b2);printchar(58);
printint(w.qqqq.b3);end;*/
/*:114*/
/*119:*/
/*292:*/
Static Void showtokenlist(p, q, l)
long p, q, l;
{
  long m, c;
  ASCIIcode matchchr = 35, n = 48;

  tally = 0;
  while (p != 0 && tally < l) {
    if (p == q) {   /*320:*/
      firstcount = tally;
      trickcount = tally + errorline - halferrorline + 1;
      if (trickcount < errorline)
	trickcount = errorline;
    }  /*:320*/
    /*293:*/
    if (p < himemmin || p > memend) {
      printesc(309);
      goto _L10;
    }
    if (mem[p - memmin].hh.UU.lh >= 4095)
      printcs(mem[p - memmin].hh.UU.lh - 4095L);
    else {
      m = mem[p - memmin].hh.UU.lh / 256;
      c = mem[p - memmin].hh.UU.lh & 255;
      if (mem[p - memmin].hh.UU.lh < 0)
	printesc(555);
      else {
	switch (m) {   /*:294*/

	case 1:
	case 2:
	case 3:
	case 4:
	case 7:
	case 8:
	case 10:
	case 11:
	case 12:
	  print(c);
	  break;

	case 6:
	  print(c);
	  print(c);
	  break;

	case 5:
	  print((long)matchchr);
	  if (c > 9) {
	    printchar(33);
	    goto _L10;
	  }
	  printchar((int)(c + 48));
	  break;

	case 13:
	  matchchr = c;
	  print(c);
	  n++;
	  printchar(n);
	  if (n > 57)
	    goto _L10;
	  break;

	case 14:
	  print(556L);
	  break;

	default:
	  printesc(555);
	  /*294:*/
	  break;
	}
      }
    }
    /*:293*/
    p = mem[p - memmin].hh.rh;
  }
  if (p != 0)
    printesc(554);
_L10: ;
}


/*:292*/
/*306:*/
Static Void runaway()
{
  halfword p;

  if (scannerstatus <= 1)
    return;
  printnl(569);
  switch (scannerstatus) {

  case 2:
    print(570L);
    p = defref;
    break;

  case 3:
    print(571L);
    p = 29997;
    break;

  case 4:
    print(572L);
    p = 29996;
    break;

  case 5:
    print(573L);
    p = defref;
    break;
  }
  printchar(63);
  println();
  showtokenlist((long)mem[p - memmin].hh.rh, 0L, errorline - 10L);
}


/*:306*/
/*:119*/
/*120:*/
Static halfword getavail()
{
  halfword p;

  p = avail;
  if (p != 0)
    avail = mem[avail - memmin].hh.rh;
  else if (memend < memmax) {
    memend++;
    p = memend;
  } else {
    himemmin--;
    p = himemmin;
    if (himemmin <= lomemmax) {
      runaway();
      overflow(300, memmax - memmin + 1L);
    }
  }
  mem[p - memmin].hh.rh = 0;
  /*dynused:=dynused+1;*/
  return p;
}


/*:120*/
/*123:*/
Static Void flushlist(p)
halfword p;
{
  halfword q, r;

  if (p == 0)
    return;
  r = p;
  do {
    q = r;
    r = mem[r - memmin].hh.rh;
    /*dynused:=dynused-1;*/
  } while (r != 0);
  mem[q - memmin].hh.rh = avail;
  avail = p;
}


/*:123*/
/*125:*/
Static halfword getnode(s)
long s;
{
  halfword Result, p, q;
  long r, t;

_L20:
  p = rover;
  do {   /*127:*/
    q = p + mem[p - memmin].hh.UU.lh;
    while (mem[q - memmin].hh.rh == 65535L) {
      t = mem[q - memmin + 1].hh.rh;
      if (q == rover)
	rover = t;
      mem[t - memmin + 1].hh.UU.lh = mem[q - memmin + 1].hh.UU.lh;
      mem[mem[q - memmin + 1].hh.UU.lh - memmin + 1].hh.rh = t;
      q += mem[q - memmin].hh.UU.lh;
    }
    r = q - s;
    if (r > p + 1) {   /*128:*/
      mem[p - memmin].hh.UU.lh = r - p;
      rover = p;
      goto _L40;
    }  /*:128*/
    if (r == p) {
      if (mem[p - memmin + 1].hh.rh != p) {   /*129:*/
	rover = mem[p - memmin + 1].hh.rh;
	t = mem[p - memmin + 1].hh.UU.lh;
	mem[rover - memmin + 1].hh.UU.lh = t;
	mem[t - memmin + 1].hh.rh = rover;
	goto _L40;
      }
      /*:129*/
    }
    mem[p - memmin].hh.UU.lh = q - p;   /*:127*/
    p = mem[p - memmin + 1].hh.rh;
  } while (p != rover);
  if (s == 1073741824L) {
    Result = 65535L;
    goto _L10;
  }
  if (lomemmax + 2 < himemmin) {
    if (lomemmax <= 65533L) {   /*126:*/
      if (himemmin - lomemmax >= 1998)
	t = lomemmax + 1000;
      else
	t = lomemmax + (himemmin - lomemmax) / 2 + 1;
      p = mem[rover - memmin + 1].hh.UU.lh;
      q = lomemmax;
      mem[p - memmin + 1].hh.rh = q;
      mem[rover - memmin + 1].hh.UU.lh = q;
      if (t > 65535L)
	t = 65535L;
      mem[q - memmin + 1].hh.rh = rover;
      mem[q - memmin + 1].hh.UU.lh = p;
      mem[q - memmin].hh.rh = 65535L;
      mem[q - memmin].hh.UU.lh = t - lomemmax;
      lomemmax = t;
      mem[lomemmax - memmin].hh.rh = 0;
      mem[lomemmax - memmin].hh.UU.lh = 0;
      rover = q;
      goto _L20;
    }  /*:126*/
  }
  overflow(300, memmax - memmin + 1L);
_L40:
  mem[r - memmin].hh.rh = 0;   /*varused:=varused+s;*/
  Result = r;
_L10:
  return Result;
}


/*:125*/
/*130:*/
Static Void freenode(p, s)
halfword p, s;
{
  halfword q;

  mem[p - memmin].hh.UU.lh = s;
  mem[p - memmin].hh.rh = 65535L;
  q = mem[rover - memmin + 1].hh.UU.lh;
  mem[p - memmin + 1].hh.UU.lh = q;
  mem[p - memmin + 1].hh.rh = rover;
  mem[rover - memmin + 1].hh.UU.lh = p;
  mem[q - memmin + 1].hh.rh = p;   /*varused:=varused-s;*/
}


/*:130*/
/*131:*/
Static Void sortavail()
{
  halfword p, q, r, oldrover;

  p = getnode(1073741824L);
  p = mem[rover - memmin + 1].hh.rh;
  mem[rover - memmin + 1].hh.rh = 65535L;
  oldrover = rover;
  while (p != oldrover) {   /*132:*/
    if (p < rover) {
      q = p;
      p = mem[q - memmin + 1].hh.rh;
      mem[q - memmin + 1].hh.rh = rover;
      rover = q;
      continue;
    }
    q = rover;
    while (mem[q - memmin + 1].hh.rh < p)
      q = mem[q - memmin + 1].hh.rh;
    r = mem[p - memmin + 1].hh.rh;
    mem[p - memmin + 1].hh.rh = mem[q - memmin + 1].hh.rh;
    mem[q - memmin + 1].hh.rh = p;
    p = r;
  }
  /*:132*/
  p = rover;
  while (mem[p - memmin + 1].hh.rh != 65535L) {
    mem[mem[p - memmin + 1].hh.rh - memmin + 1].hh.UU.lh = p;
    p = mem[p - memmin + 1].hh.rh;
  }
  mem[p - memmin + 1].hh.rh = rover;
  mem[rover - memmin + 1].hh.UU.lh = p;
}


/*:131*/
/*136:*/
Static halfword newnullbox()
{
  halfword p;

  p = getnode(7L);
  mem[p - memmin].hh.UU.U2.b0 = 0;
  mem[p - memmin].hh.UU.U2.b1 = 0;
  mem[p - memmin + 1].int_ = 0;
  mem[p - memmin + 2].int_ = 0;
  mem[p - memmin + 3].int_ = 0;
  mem[p - memmin + 4].int_ = 0;
  mem[p - memmin + 5].hh.rh = 0;
  mem[p - memmin + 5].hh.UU.U2.b0 = 0;
  mem[p - memmin + 5].hh.UU.U2.b1 = 0;
  mem[p - memmin + 6].gr = 0.0;
  return p;
}


/*:136*/
/*139:*/
Static halfword newrule()
{
  halfword p;

  p = getnode(4L);
  mem[p - memmin].hh.UU.U2.b0 = 2;
  mem[p - memmin].hh.UU.U2.b1 = 0;
  mem[p - memmin + 1].int_ = -1073741824L;
  mem[p - memmin + 2].int_ = -1073741824L;
  mem[p - memmin + 3].int_ = -1073741824L;
  return p;
}


/*:139*/
/*144:*/
Static halfword newligature(f, c, q)
quarterword f, c;
halfword q;
{
  halfword p;

  p = getnode(2L);
  mem[p - memmin].hh.UU.U2.b0 = 6;
  mem[p - memmin + 1].hh.UU.U2.b0 = f;
  mem[p - memmin + 1].hh.UU.U2.b1 = c;
  mem[p - memmin + 1].hh.rh = q;
  mem[p - memmin].hh.UU.U2.b1 = 0;
  return p;
}


Static halfword newligitem(c)
quarterword c;
{
  halfword p;

  p = getnode(2L);
  mem[p - memmin].hh.UU.U2.b1 = c;
  mem[p - memmin + 1].hh.rh = 0;
  return p;
}


/*:144*/
/*145:*/
Static halfword newdisc()
{
  halfword p;

  p = getnode(2L);
  mem[p - memmin].hh.UU.U2.b0 = 7;
  mem[p - memmin].hh.UU.U2.b1 = 0;
  mem[p - memmin + 1].hh.UU.lh = 0;
  mem[p - memmin + 1].hh.rh = 0;
  return p;
}


/*:145*/
/*147:*/
Static halfword newmath(w, s)
scaled w;
smallnumber s;
{
  halfword p;

  p = getnode(2L);
  mem[p - memmin].hh.UU.U2.b0 = 9;
  mem[p - memmin].hh.UU.U2.b1 = s;
  mem[p - memmin + 1].int_ = w;
  return p;
}


/*:147*/
/*151:*/
Static halfword newspec(p)
halfword p;
{
  halfword q;

  q = getnode(4L);
  mem[q - memmin] = mem[p - memmin];
  mem[q - memmin].hh.rh = 0;
  mem[q - memmin + 1].int_ = mem[p - memmin + 1].int_;
  mem[q - memmin + 2].int_ = mem[p - memmin + 2].int_;
  mem[q - memmin + 3].int_ = mem[p - memmin + 3].int_;
  return q;
}


/*:151*/
/*152:*/
Static halfword newparamglue(n)
smallnumber n;
{
  halfword p, q;

  p = getnode(2L);
  mem[p - memmin].hh.UU.U2.b0 = 10;
  mem[p - memmin].hh.UU.U2.b1 = n + 1;
  mem[p - memmin + 1].hh.rh = 0;
  q = eqtb[n+2881].hh.rh;   /*224:*/
  /*:224*/
  mem[p - memmin + 1].hh.UU.lh = q;
  mem[q - memmin].hh.rh++;
  return p;
}


/*:152*/
/*153:*/
Static halfword newglue(q)
halfword q;
{
  halfword p;

  p = getnode(2L);
  mem[p - memmin].hh.UU.U2.b0 = 10;
  mem[p - memmin].hh.UU.U2.b1 = 0;
  mem[p - memmin + 1].hh.rh = 0;
  mem[p - memmin + 1].hh.UU.lh = q;
  mem[q - memmin].hh.rh++;
  return p;
}


/*:153*/
/*154:*/
Static halfword newskipparam(n)
smallnumber n;
{
  halfword p;

  tempptr = newspec(eqtb[n+2881].hh.rh);   /*224:*/
  /*:224*/
  p = newglue(tempptr);
  mem[tempptr - memmin].hh.rh = 0;
  mem[p - memmin].hh.UU.U2.b1 = n + 1;
  return p;
}


/*:154*/
/*156:*/
Static halfword newkern(w)
scaled w;
{
  halfword p;

  p = getnode(2L);
  mem[p - memmin].hh.UU.U2.b0 = 11;
  mem[p - memmin].hh.UU.U2.b1 = 0;
  mem[p - memmin + 1].int_ = w;
  return p;
}


/*:156*/
/*158:*/
Static halfword newpenalty(m)
long m;
{
  halfword p;

  p = getnode(2L);
  mem[p - memmin].hh.UU.U2.b0 = 12;
  mem[p - memmin].hh.UU.U2.b1 = 0;
  mem[p - memmin + 1].int_ = m;
  return p;
}


/*:158*/
/*167:*/
/*procedure checkmem(printlocs:boolean);
label 31,32;var p,q:halfword;clobbered:boolean;
begin for p:=memmin to lomemmax do free[p]:=false;
for p:=himemmin to memend do free[p]:=false;[168:]p:=avail;q:=0;
clobbered:=false;
while p<>0 do begin if(p>memend)or(p<himemmin)then clobbered:=true else
if free[p]then clobbered:=true;if clobbered then begin printnl(301);
printint(q);goto 31;end;free[p]:=true;q:=p;p:=mem[q].hh.rh;end;
31:[:168];[169:]p:=rover;q:=0;clobbered:=false;
repeat if(p>=lomemmax)or(p<memmin)then clobbered:=true else if(mem[p+1].
hh.rh>=lomemmax)or(mem[p+1].hh.rh<memmin)then clobbered:=true else if
not((mem[p].hh.rh=65535))or(mem[p].hh.lh<2)or(p+mem[p].hh.lh>lomemmax)or
(mem[mem[p+1].hh.rh+1].hh.lh<>p)then clobbered:=true;
if clobbered then begin printnl(302);printint(q);goto 32;end;
for q:=p to p+mem[p].hh.lh-1 do begin if free[q]then begin printnl(303);
printint(q);goto 32;end;free[q]:=true;end;q:=p;p:=mem[p+1].hh.rh;
until p=rover;32:[:169];[170:]p:=memmin;
while p<=lomemmax do begin if(mem[p].hh.rh=65535)then begin printnl(304)
;printint(p);end;while(p<=lomemmax)and not free[p]do p:=p+1;
while(p<=lomemmax)and free[p]do p:=p+1;end[:170];
if printlocs then[171:]begin printnl(305);
for p:=memmin to lomemmax do if not free[p]and((p>waslomax)or wasfree[p]
)then begin printchar(32);printint(p);end;
for p:=himemmin to memend do if not free[p]and((p<washimin)or(p>
wasmemend)or wasfree[p])then begin printchar(32);printint(p);end;
end[:171];for p:=memmin to lomemmax do wasfree[p]:=free[p];
for p:=himemmin to memend do wasfree[p]:=free[p];wasmemend:=memend;
waslomax:=lomemmax;washimin:=himemmin;end;*/
/*:167*/
/*172:*/
/*procedure searchmem(p:halfword);var q:integer;
begin for q:=memmin to lomemmax do begin if mem[q].hh.rh=p then begin
printnl(306);printint(q);printchar(41);end;
if mem[q].hh.lh=p then begin printnl(307);printint(q);printchar(41);end;
end;
for q:=himemmin to memend do begin if mem[q].hh.rh=p then begin printnl(
306);printint(q);printchar(41);end;
if mem[q].hh.lh=p then begin printnl(307);printint(q);printchar(41);end;
end;
[255:]for q:=1 to 3933 do begin if eqtb[q].hh.rh=p then begin printnl(
501);printint(q);printchar(41);end;end[:255];
[285:]if saveptr>0 then for q:=0 to saveptr-1 do begin if savestack[q].
hh.rh=p then begin printnl(546);printint(q);printchar(41);end;end[:285];
[933:]for q:=0 to 307 do begin if hyphlist[q]=p then begin printnl(940);
printint(q);printchar(41);end;end[:933];end;*/
/*:172*/
/*174:*/
Static Void shortdisplay(p)
long p;
{
  long n;

  while (p > memmin) {
    if (p >= himemmin) {
      if (p <= memend) {
	if (mem[p - memmin].hh.UU.U2.b0 != fontinshortdisplay) {
	  if (mem[p - memmin].hh.UU.U2.b0 > fontmax)
	    printchar(42);
	  else
	    printesc(hash[mem[p - memmin].hh.UU.U2.b0 + 2110].rh);
	  /*267:*/
	  /*:267*/
	  printchar(32);
	  fontinshortdisplay = mem[p - memmin].hh.UU.U2.b0;
	}
	print((long)mem[p - memmin].hh.UU.U2.b1);
      }
    } else {
      switch (mem[p - memmin].hh.UU.U2.b0) {   /*:175*/

      case 0:
      case 1:
      case 3:
      case 8:
      case 4:
      case 5:
      case 13:
	print(308L);
	break;

      case 2:
	printchar(124);
	break;

      case 10:
	if (mem[p - memmin + 1].hh.UU.lh != 0)
	  printchar(32);
	break;

      case 9:
	printchar(36);
	break;

      case 6:
	shortdisplay((long)mem[p - memmin + 1].hh.rh);
	break;

      case 7:
	shortdisplay((long)mem[p - memmin + 1].hh.UU.lh);
	shortdisplay((long)mem[p - memmin + 1].hh.rh);
	n = mem[p - memmin].hh.UU.U2.b1;
	while (n > 0) {
	  if (mem[p - memmin].hh.rh != 0)
	    p = mem[p - memmin].hh.rh;
	  n--;
	}
	break;
      }
    }
    /*175:*/
    p = mem[p - memmin].hh.rh;
  }
}


/*:174*/
/*176:*/
Static Void printfontandchar(p)
long p;
{
  if (p > memend) {
    printesc(309);
    return;
  }
  if (mem[p - memmin].hh.UU.U2.b0 > fontmax)
    printchar(42);
  else
    printesc(hash[mem[p - memmin].hh.UU.U2.b0 + 2110].rh);
  /*267:*/
  /*:267*/
  printchar(32);
  print((long)mem[p - memmin].hh.UU.U2.b1);
}


Static Void printmark(p)
long p;
{
  printchar(123);
  if (p < himemmin || p > memend)
    printesc(309);
  else
    showtokenlist((long)mem[p - memmin].hh.rh, 0L, maxprintline - 10L);
  printchar(125);
}


Static Void printruledimen(d)
scaled d;
{
  if (d == -1073741824L)
    printchar(42);
  else
    printscaled(d);
}


/*:176*/
/*177:*/
Static Void printglue(d, order, s)
scaled d;
long order;
strnumber s;
{
  printscaled(d);
  if ((unsigned long)order > 3) {
    print(310L);
    return;
  }
  if (order <= 0) {
    if (s != 0)
      print((long)s);
    return;
  }
  print(311L);
  while (order > 1) {
    printchar(108);
    order--;
  }
}


/*:177*/
/*178:*/
Static Void printspec(p, s)
long p;
strnumber s;
{
  if ((unsigned long)p >= lomemmax) {
    printchar(42);
    return;
  }
  printscaled(mem[p - memmin + 1].int_);
  if (s != 0)
    print((long)s);
  if (mem[p - memmin + 2].int_ != 0) {
    print(312L);
    printglue(mem[p - memmin + 2].int_, (long)mem[p - memmin].hh.UU.U2.b0, s);
  }
  if (mem[p - memmin + 3].int_ != 0) {
    print(313L);
    printglue(mem[p - memmin + 3].int_, (long)mem[p - memmin].hh.UU.U2.b1, s);
  }
}


/*:178*/
/*179:*/
/*691:*/
Static Void printfamandchar(p)
halfword p;
{
  printesc(464);
  printint((long)mem[p - memmin].hh.UU.U2.b0);
  printchar(32);
  print((long)mem[p - memmin].hh.UU.U2.b1);
}


Static Void printdelimiter(p)
halfword p;
{
  long a;

  a = mem[p - memmin].qqqq.b0 * 256 + mem[p - memmin].qqqq.b1;
  a = a * 4096 + mem[p - memmin].qqqq.b2 * 256 + mem[p - memmin].qqqq.b3;
  if (a < 0)
    printint(a);
  else
    printhex(a);
}


/*:691*/
/*692:*/
Static Void showinfo PV();


Static Void printsubsidiarydata(p, c)
halfword p;
ASCIIcode c;
{
  if (poolptr - strstart[strptr] >= depththreshold) {
    if (mem[p - memmin].hh.rh != 0)
      print(314L);
    return;
  }
  strpool[poolptr] = c;
  poolptr++;
  tempptr = p;
  switch (mem[p - memmin].hh.rh) {

  case 1:
    println();
    printcurrentstring();
    printfamandchar(p);
    break;

  case 2:
    showinfo();
    break;

  case 3:
    if (mem[p - memmin].hh.UU.lh == 0) {
      println();
      printcurrentstring();
      print(860L);
    } else
      showinfo();
    break;
  }
  poolptr--;
}


/*:692*/
/*694:*/
Static Void printstyle(c)
long c;
{
  switch (c / 2) {

  case 0:
    printesc(861);
    break;

  case 1:
    printesc(862);
    break;

  case 2:
    printesc(863);
    break;

  case 3:
    printesc(864);
    break;

  default:
    print(865L);
    break;
  }
}


/*:694*/
/*225:*/
Static Void printskipparam(n)
long n;
{
  switch (n) {

  case 0:
    printesc(376);
    break;

  case 1:
    printesc(377);
    break;

  case 2:
    printesc(378);
    break;

  case 3:
    printesc(379);
    break;

  case 4:
    printesc(380);
    break;

  case 5:
    printesc(381);
    break;

  case 6:
    printesc(382);
    break;

  case 7:
    printesc(383);
    break;

  case 8:
    printesc(384);
    break;

  case 9:
    printesc(385);
    break;

  case 10:
    printesc(386);
    break;

  case 11:
    printesc(387);
    break;

  case 12:
    printesc(388);
    break;

  case 13:
    printesc(389);
    break;

  case 14:
    printesc(390);
    break;

  case 15:
    printesc(391);
    break;

  case 16:
    printesc(392);
    break;

  case 17:
    printesc(393);
    break;

  default:
    print(394L);
    break;
  }
}


/*:225*/
/*:179*/
/*182:*/
Static Void shownodelist(p)
long p;
{
  long n = 0;
  double g;

  if (poolptr - strstart[strptr] > depththreshold) {
    if (p > 0)
      print(314L);
    goto _L10;
  }
  while (p > memmin) {
    println();
    printcurrentstring();
    if (p > memend) {
      print(315L);
      goto _L10;
    }
    n++;
    if (n > breadthmax) {
      print(316L);
      goto _L10;
    }
    /*183:*/
    if (p >= himemmin)
      printfontandchar(p);
    else {   /*184:*/
      switch (mem[p - memmin].hh.UU.U2.b0) {

      case 0:
      case 1:
      case 13:
	if (mem[p - memmin].hh.UU.U2.b0 == 0)
	  printesc(104);
	else if (mem[p - memmin].hh.UU.U2.b0 == 1)
	  printesc(118);
	else
	  printesc(318);
	print(319L);
	printscaled(mem[p - memmin + 3].int_);
	printchar(43);
	printscaled(mem[p - memmin + 2].int_);
	print(320L);
	printscaled(mem[p - memmin + 1].int_);
	if (mem[p - memmin].hh.UU.U2.b0 == 13) {   /*185:*/
	  if (mem[p - memmin].hh.UU.U2.b1 != 0) {
	    print(286L);
	    printint(mem[p - memmin].hh.UU.U2.b1 + 1L);
	    print(322L);
	  }
	  if (mem[p - memmin + 6].int_ != 0) {
	    print(323L);
	    printglue(mem[p - memmin + 6].int_,
		      (long)mem[p - memmin + 5].hh.UU.U2.b1, 0);
	  }
	  if (mem[p - memmin + 4].int_ != 0) {
	    print(324L);
	    printglue(mem[p - memmin + 4].int_,
		      (long)mem[p - memmin + 5].hh.UU.U2.b0, 0);
	  }
	}
	/*:185*/
	else {
	  g = mem[p - memmin + 6].gr;
	  if (g != 0.0 && mem[p - memmin + 5].hh.UU.U2.b0 != 0) {
	    print(325L);
	    if (mem[p - memmin + 5].hh.UU.U2.b0 == 2)
	      print(326L);
	    if (labs(mem[p - memmin + 6].int_) < 1048576L)
	      print(327L);
	    else if (fabs(g) > 20000.0) {
	      if (g > 0.0)
		printchar(62);
	      else
		print(328L);
	      printglue(1310720000L, (long)mem[p - memmin + 5].hh.UU.U2.b1, 0);
	    } else
	      printglue((long)floor(65536L * g + 0.5),
			(long)mem[p - memmin + 5].hh.UU.U2.b1, 0);
	  }  /*:186*/
	  if (mem[p - memmin + 4].int_ != 0) {
	    print(321L);
	    printscaled(mem[p - memmin + 4].int_);
	  }
	}
	/*186:*/
	strpool[poolptr] = 46;
	poolptr++;
	shownodelist((long)mem[p - memmin + 5].hh.rh);
	poolptr--;
	break;
	/*:184*/

      case 2:   /*187:*/
	printesc(329);
	printruledimen(mem[p - memmin + 3].int_);
	printchar(43);
	printruledimen(mem[p - memmin + 2].int_);
	print(320L);
	printruledimen(mem[p - memmin + 1].int_);
	break;
	/*:187*/

      case 3:   /*188:*/
	printesc(330);
	printint((long)mem[p - memmin].hh.UU.U2.b1);
	print(331L);
	printscaled(mem[p - memmin + 3].int_);
	print(332L);
	printspec((long)mem[p - memmin + 4].hh.rh, 0);
	printchar(44);
	printscaled(mem[p - memmin + 2].int_);
	print(333L);
	printint(mem[p - memmin + 1].int_);
	strpool[poolptr] = 46;
	poolptr++;
	shownodelist((long)mem[p - memmin + 4].hh.UU.lh);
	poolptr--;
	break;
	/*:188*/

      case 8:   /*1356:*/
	switch (mem[p - memmin].hh.UU.U2.b1) {

	case 0:
	  printwritewhatsit(1285, (int)p);
	  printchar(61);
	  printfilename((long)mem[p - memmin + 1].hh.rh,
			(long)mem[p - memmin + 2].hh.UU.lh,
			(long)mem[p - memmin + 2].hh.rh);
	  break;

	case 1:
	  printwritewhatsit(594, (int)p);
	  printmark((long)mem[p - memmin + 1].hh.rh);
	  break;

	case 2:
	  printwritewhatsit(1286, (int)p);
	  break;

	case 3:
	  printesc(1287);
	  printmark((long)mem[p - memmin + 1].hh.rh);
	  break;

	case 4:
	  printesc(1289);
	  printint((long)mem[p - memmin + 1].hh.rh);
	  print(1292L);
	  printint((long)mem[p - memmin + 1].hh.UU.U2.b0);
	  printchar(44);
	  printint((long)mem[p - memmin + 1].hh.UU.U2.b1);
	  printchar(41);
	  break;

	default:
	  print(1293L);
	  break;
	}/*:1356*/
	break;

      case 10:   /*189:*/
	if (mem[p - memmin].hh.UU.U2.b1 >= 100) {   /*190:*/
	  printesc(338);
	  if (mem[p - memmin].hh.UU.U2.b1 == 101)
	    printchar(99);
	  else if (mem[p - memmin].hh.UU.U2.b1 == 102)
	    printchar(120);
	  print(339L);
	  printspec((long)mem[p - memmin + 1].hh.UU.lh, 0);
	  strpool[poolptr] = 46;
	  poolptr++;
	  shownodelist((long)mem[p - memmin + 1].hh.rh);
	  poolptr--;
	}
	/*:190*/
	else {
	  printesc(334);
	  if (mem[p - memmin].hh.UU.U2.b1 != 0) {
	    printchar(40);
	    if (mem[p - memmin].hh.UU.U2.b1 < 98)
	      printskipparam(mem[p - memmin].hh.UU.U2.b1 - 1L);
	    else if (mem[p - memmin].hh.UU.U2.b1 == 98)
	      printesc(335);
	    else
	      printesc(336);
	    printchar(41);
	  }
	  if (mem[p - memmin].hh.UU.U2.b1 != 98) {
	    printchar(32);
	    if (mem[p - memmin].hh.UU.U2.b1 < 98)
	      printspec((long)mem[p - memmin + 1].hh.UU.lh, 0);
	    else
	      printspec((long)mem[p - memmin + 1].hh.UU.lh, 337);
	  }
	}
	break;

      /*:189*/
      case 11:   /*191:*/
	if (mem[p - memmin].hh.UU.U2.b1 != 99) {
	  printesc(340);
	  if (mem[p - memmin].hh.UU.U2.b1 != 0)
	    printchar(32);
	  printscaled(mem[p - memmin + 1].int_);
	  if (mem[p - memmin].hh.UU.U2.b1 == 2)
	    print(341L);
	} else {
	  printesc(342);
	  printscaled(mem[p - memmin + 1].int_);
	  print(337L);
	}
	break;

      /*:191*/
      case 9:   /*192:*/
	printesc(343);
	if (mem[p - memmin].hh.UU.U2.b1 == 0)
	  print(344L);
	else
	  print(345L);
	if (mem[p - memmin + 1].int_ != 0) {
	  print(346L);
	  printscaled(mem[p - memmin + 1].int_);
	}
	break;
	/*:192*/

      case 6:   /*193:*/
	printfontandchar(p + 1);
	print(347L);
	if (mem[p - memmin].hh.UU.U2.b1 > 1)
	  printchar(124);
	fontinshortdisplay = mem[p - memmin + 1].hh.UU.U2.b0;
	shortdisplay((long)mem[p - memmin + 1].hh.rh);
	if (mem[p - memmin].hh.UU.U2.b1 & 1)
	  printchar(124);
	printchar(41);
	break;
	/*:193*/

      case 12:   /*194:*/
	printesc(348);
	printint(mem[p - memmin + 1].int_);
	break;
	/*:194*/

      case 7:   /*195:*/
	printesc(349);
	if (mem[p - memmin].hh.UU.U2.b1 > 0) {
	  print(350L);
	  printint((long)mem[p - memmin].hh.UU.U2.b1);
	}
	strpool[poolptr] = 46;
	poolptr++;
	shownodelist((long)mem[p - memmin + 1].hh.UU.lh);
	poolptr--;
	strpool[poolptr] = 124;
	poolptr++;
	shownodelist((long)mem[p - memmin + 1].hh.rh);
	poolptr--;
	break;
	/*:195*/

      case 4:   /*196:*/
	printesc(351);
	printmark(mem[p - memmin + 1].int_);
	break;
	/*:196*/

      case 5:   /*197:*/
	printesc(352);
	strpool[poolptr] = 46;
	poolptr++;
	shownodelist(mem[p - memmin + 1].int_);
	poolptr--;
	break;
	/*:197*/
	/*690:*/

      case 14:
	printstyle((long)mem[p - memmin].hh.UU.U2.b1);
	break;

      case 15:   /*695:*/
	printesc(525);
	strpool[poolptr] = 68;
	poolptr++;
	shownodelist((long)mem[p - memmin + 1].hh.UU.lh);
	poolptr--;
	strpool[poolptr] = 84;
	poolptr++;
	shownodelist((long)mem[p - memmin + 1].hh.rh);
	poolptr--;
	strpool[poolptr] = 83;
	poolptr++;
	shownodelist((long)mem[p - memmin + 2].hh.UU.lh);
	poolptr--;
	strpool[poolptr] = 115;
	poolptr++;
	shownodelist((long)mem[p - memmin + 2].hh.rh);
	poolptr--;
	break;
	/*:695*/

      case 16:
      case 17:
      case 18:
      case 19:
      case 20:
      case 21:
      case 22:
      case 23:
      case 24:
      case 27:
      case 26:
      case 29:
      case 28:
      case 30:
      case 31:   /*696:*/
	switch (mem[p - memmin].hh.UU.U2.b0) {

	case 16:
	  printesc(866);
	  break;

	case 17:
	  printesc(867);
	  break;

	case 18:
	  printesc(868);
	  break;

	case 19:
	  printesc(869);
	  break;

	case 20:
	  printesc(870);
	  break;

	case 21:
	  printesc(871);
	  break;

	case 22:
	  printesc(872);
	  break;

	case 23:
	  printesc(873);
	  break;

	case 27:
	  printesc(874);
	  break;

	case 26:
	  printesc(875);
	  break;

	case 29:
	  printesc(539);
	  break;

	case 24:
	  printesc(533);
	  printdelimiter((int)(p + 4));
	  break;

	case 28:
	  printesc(508);
	  printfamandchar((int)(p + 4));
	  break;

	case 30:
	  printesc(876);
	  printdelimiter((int)(p + 1));
	  break;

	case 31:
	  printesc(877);
	  printdelimiter((int)(p + 1));
	  break;
	}
	if (mem[p - memmin].hh.UU.U2.b1 != 0) {
	  if (mem[p - memmin].hh.UU.U2.b1 == 1)
	    printesc(878);
	  else
	    printesc(879);
	}
	if (mem[p - memmin].hh.UU.U2.b0 < 30)
	  printsubsidiarydata((int)(p + 1), 46);
	printsubsidiarydata((int)(p + 2), 94);
	printsubsidiarydata((int)(p + 3), 95);
	break;
	/*:696*/

      case 25:   /*697:*/
	printesc(880);
	if (mem[p - memmin + 1].int_ == 1073741824L)
	  print(881L);
	else
	  printscaled(mem[p - memmin + 1].int_);
	if (mem[p - memmin + 4].qqqq.b0 != 0 ||
	    mem[p - memmin + 4].qqqq.b1 != 0 ||
	    mem[p - memmin + 4].qqqq.b2 != 0 ||
	    mem[p - memmin + 4].qqqq.b3 != 0) {
	  print(882L);
	  printdelimiter((int)(p + 4));
	}
	if (mem[p - memmin + 5].qqqq.b0 != 0 ||
	    mem[p - memmin + 5].qqqq.b1 != 0 ||
	    mem[p - memmin + 5].qqqq.b2 != 0 ||
	    mem[p - memmin + 5].qqqq.b3 != 0) {
	  print(883L);
	  printdelimiter((int)(p + 5));
	}
	printsubsidiarydata((int)(p + 2), 92);
	printsubsidiarydata((int)(p + 3), 47);
	break;
	/*:697*/

      /*:690*/
      default:
	print(317L);
	break;
      }
      /*:183*/
    }
    p = mem[p - memmin].hh.rh;
  }
_L10: ;
}


/*:182*/
/*198:*/
Static Void showbox(p)
halfword p;
{   /*236:*/
  depththreshold = eqtb[5287].int_;
  breadthmax = eqtb[5286].int_;   /*:236*/
  if (breadthmax <= 0)
    breadthmax = 5;
  if (poolptr + depththreshold >= poolsize)
    depththreshold = poolsize - poolptr - 1;
  shownodelist((long)p);
  println();
}


/*:198*/
/*200:*/
Static Void deletetokenref(p)
halfword p;
{
  if (mem[p - memmin].hh.UU.lh == 0)
    flushlist(p);
  else
    mem[p - memmin].hh.UU.lh--;
}


/*:200*/
/*201:*/
Static Void deleteglueref(p)
halfword p;
{
  if (mem[p - memmin].hh.rh == 0)
    freenode(p, 4);
  else
    mem[p - memmin].hh.rh--;
}


/*:201*/
/*202:*/
Static Void flushnodelist(p)
halfword p;
{
  halfword q;

  while (p != 0) {
    q = mem[p - memmin].hh.rh;
    if (p >= himemmin) {
      mem[p - memmin].hh.rh = avail;
      avail = p;
      /*dynused:=dynused-1;*/
    } else {
      switch (mem[p - memmin].hh.UU.U2.b0) {

      case 0:
      case 1:
      case 13:
	flushnodelist(mem[p - memmin + 5].hh.rh);
	freenode(p, 7);
	goto _L30;
	break;

      case 2:
	freenode(p, 4);
	goto _L30;
	break;

      case 3:
	flushnodelist(mem[p - memmin + 4].hh.UU.lh);
	deleteglueref(mem[p - memmin + 4].hh.rh);
	freenode(p, 5);
	goto _L30;
	break;

      case 8:   /*1358:*/
	switch (mem[p - memmin].hh.UU.U2.b1) {

	case 0:
	  freenode(p, 3);
	  break;

	case 1:
	case 3:
	  deletetokenref(mem[p - memmin + 1].hh.rh);
	  freenode(p, 2);
	  goto _L30;
	  break;

	case 2:
	case 4:
	  freenode(p, 2);
	  break;

	default:
	  confusion(1295);
	  break;
	}
	goto _L30;
	break;
	/*:1358*/

      case 10:
	if (mem[mem[p - memmin + 1].hh.UU.lh - memmin].hh.rh == 0)
	  freenode(mem[p - memmin + 1].hh.UU.lh, 4);
	else
	  mem[mem[p - memmin + 1].hh.UU.lh - memmin].hh.rh--;
	if (mem[p - memmin + 1].hh.rh != 0)
	  flushnodelist(mem[p - memmin + 1].hh.rh);
	break;

      case 11:
      case 9:
      case 12:
	/* blank case */
	break;

      case 6:
	flushnodelist(mem[p - memmin + 1].hh.rh);
	break;

      case 4:
	deletetokenref((int)mem[p - memmin + 1].int_);
	break;

      case 7:
	flushnodelist(mem[p - memmin + 1].hh.UU.lh);
	flushnodelist(mem[p - memmin + 1].hh.rh);
	break;

      case 5:   /*698:*/
	flushnodelist((int)mem[p - memmin + 1].int_);
	break;

      case 14:
	freenode(p, 3);
	goto _L30;
	break;

      case 15:
	flushnodelist(mem[p - memmin + 1].hh.UU.lh);
	flushnodelist(mem[p - memmin + 1].hh.rh);
	flushnodelist(mem[p - memmin + 2].hh.UU.lh);
	flushnodelist(mem[p - memmin + 2].hh.rh);
	freenode(p, 3);
	goto _L30;
	break;

      case 16:
      case 17:
      case 18:
      case 19:
      case 20:
      case 21:
      case 22:
      case 23:
      case 24:
      case 27:
      case 26:
      case 29:
      case 28:
	if (mem[p - memmin + 1].hh.rh >= 2)
	  flushnodelist(mem[p - memmin + 1].hh.UU.lh);
	if (mem[p - memmin + 2].hh.rh >= 2)
	  flushnodelist(mem[p - memmin + 2].hh.UU.lh);
	if (mem[p - memmin + 3].hh.rh >= 2)
	  flushnodelist(mem[p - memmin + 3].hh.UU.lh);
	if (mem[p - memmin].hh.UU.U2.b0 == 24)
	  freenode(p, 5);
	else if (mem[p - memmin].hh.UU.U2.b0 == 28)
	  freenode(p, 5);
	else
	  freenode(p, 4);
	goto _L30;
	break;

      case 30:
      case 31:
	freenode(p, 4);
	goto _L30;
	break;

      case 25:
	flushnodelist(mem[p - memmin + 2].hh.UU.lh);
	flushnodelist(mem[p - memmin + 3].hh.UU.lh);
	freenode(p, 6);
	goto _L30;
	break;

      /*:698*/
      default:
	confusion(353);
	break;
      }
      freenode(p, 2);
_L30: ;
    }
    p = q;
  }
}


/*:202*/
/*204:*/
Static halfword copynodelist(p)
halfword p;
{
  halfword h, q, r;
  char words;

  h = getavail();
  q = h;
  while (p != 0) {   /*205:*/
    words = 1;
    if (p >= himemmin)
      r = getavail();
    else {
      switch (mem[p - memmin].hh.UU.U2.b0) {   /*:206*/

      case 0:
      case 1:
      case 13:
	r = getnode(7L);
	mem[r - memmin + 6] = mem[p - memmin + 6];
	mem[r - memmin + 5] = mem[p - memmin + 5];
	mem[r - memmin + 5].hh.rh = copynodelist(mem[p - memmin + 5].hh.rh);
	words = 5;
	break;

      case 2:
	r = getnode(4L);
	words = 4;
	break;

      case 3:
	r = getnode(5L);
	mem[r - memmin + 4] = mem[p - memmin + 4];
	mem[mem[p - memmin + 4].hh.rh - memmin].hh.rh++;
	mem[r - memmin + 4].hh.UU.lh = copynodelist(mem[p - memmin + 4].hh.UU.lh);
	words = 4;
	break;

      case 8:   /*1357:*/
	switch (mem[p - memmin].hh.UU.U2.b1) {

	case 0:
	  r = getnode(3L);
	  words = 3;
	  break;

	case 1:
	case 3:
	  r = getnode(2L);
	  mem[mem[p - memmin + 1].hh.rh - memmin].hh.UU.lh++;
	  words = 2;
	  break;

	case 2:
	case 4:
	  r = getnode(2L);
	  words = 2;
	  break;

	default:
	  confusion(1294);
	  break;
	}/*:1357*/
	break;

      case 10:
	r = getnode(2L);
	mem[mem[p - memmin + 1].hh.UU.lh - memmin].hh.rh++;
	mem[r - memmin + 1].hh.UU.lh = mem[p - memmin + 1].hh.UU.lh;
	mem[r - memmin + 1].hh.rh = copynodelist(mem[p - memmin + 1].hh.rh);
	break;

      case 11:
      case 9:
      case 12:
	r = getnode(2L);
	words = 2;
	break;

      case 6:
	r = getnode(2L);
	mem[r - memmin + 1] = mem[p - memmin + 1];
	mem[r - memmin + 1].hh.rh = copynodelist(mem[p - memmin + 1].hh.rh);
	break;

      case 7:
	r = getnode(2L);
	mem[r - memmin + 1].hh.UU.lh = copynodelist(mem[p - memmin + 1].hh.UU.lh);
	mem[r - memmin + 1].hh.rh = copynodelist(mem[p - memmin + 1].hh.rh);
	break;

      case 4:
	r = getnode(2L);
	mem[mem[p - memmin + 1].int_ - memmin].hh.UU.lh++;
	words = 2;
	break;

      case 5:
	r = getnode(2L);
	mem[r - memmin + 1].int_ = copynodelist((int)mem[p - memmin + 1].int_);
	break;

      default:
	confusion(354);
	break;
      }
    }
    /*206:*/
    while (words > 0) {   /*:205*/
      words--;
      mem[r + words - memmin] = mem[p + words - memmin];
    }
    mem[q - memmin].hh.rh = r;
    q = r;
    p = mem[p - memmin].hh.rh;
  }
  mem[q - memmin].hh.rh = 0;
  q = mem[h - memmin].hh.rh;
  mem[h - memmin].hh.rh = avail;
  avail = h;   /*dynused:=dynused-1;*/
  return q;
}


/*:204*/
/*211:*/
Static Void printmode(m)
long m;
{
  if (m > 0) {
    switch (m / 101) {

    case 0:
      print(355L);
      break;

    case 1:
      print(356L);
      break;

    case 2:
      print(357L);
      break;
    }
  } else if (m == 0)
    print(358L);
  else {
    switch (-m / 101) {

    case 0:
      print(359L);
      break;

    case 1:
      print(360L);
      break;

    case 2:
      print(343L);
      break;
    }
  }
  print(361L);
}


/*:211*/
/*216:*/
Static Void pushnest()
{
  if (nestptr > maxneststack) {
    maxneststack = nestptr;
    if (nestptr == nestsize)
      overflow(362, (long)nestsize);
  }
  nest[nestptr] = curlist;
  nestptr++;
  curlist.headfield = getavail();
  curlist.tailfield = curlist.headfield;
  curlist.pgfield = 0;
  curlist.mlfield = line;
}


/*:216*/
/*217:*/
Static Void popnest()
{
  mem[curlist.headfield - memmin].hh.rh = avail;
  avail = curlist.headfield;   /*dynused:=dynused-1;*/
  nestptr--;
  curlist = nest[nestptr];
}


/*:217*/
/*218:*/
Static Void printtotals PV();


Static Void showactivities()
{
  char p;
  short m;
  memoryword a;
  halfword q, r;
  long t;
  short TEMP;

  nest[nestptr] = curlist;
  printnl(338);
  println();
  for (TEMP = nestptr; TEMP >= 0; TEMP--) {
    p = TEMP;
    m = nest[p].modefield;
    a = nest[p].auxfield;
    printnl(363);
    printmode((long)m);
    print(364L);
    printint(labs(nest[p].mlfield));
    if (m == 102) {
      if (nest[p].pgfield != 8585216L) {
	print(365L);
	printint(nest[p].pgfield % 65536L);
	print(366L);
	printint(nest[p].pgfield / 4194304L);
	printchar(44);
	printint((nest[p].pgfield / 65536L) & 63);
	printchar(41);
      }
    }
    if (nest[p].mlfield < 0)
      print(367L);
    if (p == 0) {   /*986:*/
      if (29998 != pagetail) {
	printnl(980);
	if (outputactive)
	  print(981L);
	showbox(mem[29998 - memmin].hh.rh);
	if (pagecontents > 0) {
	  printnl(982);
	  printtotals();
	  printnl(983);
	  printscaled(pagesofar[0]);
	  r = mem[30000 - memmin].hh.rh;
	  while (r != 30000) {
	    println();
	    printesc(330);
	    t = mem[r - memmin].hh.UU.U2.b1;
	    printint(t);
	    print(984L);
	    if (eqtb[t+5317].int_ == 1000)
	      t = mem[r - memmin + 3].int_;
	    else
	      t = xovern(mem[r - memmin + 3].int_, 1000L) * eqtb[t+5317].int_;
	    printscaled(t);
	    if (mem[r - memmin].hh.UU.U2.b0 == 1) {
	      q = 29998;
	      t = 0;
	      do {
		q = mem[q - memmin].hh.rh;
		if (mem[q - memmin].hh.UU.U2.b0 == 3 &&
		    mem[q - memmin].hh.UU.U2.b1 == mem[r - memmin].hh.UU.U2.b1)
		  t++;
	      } while (q != mem[r - memmin + 1].hh.UU.lh);
	      print(985L);
	      printint(t);
	      print(986L);
	    }
	    r = mem[r - memmin].hh.rh;
	  }
	}
      }  /*:986*/
      if (mem[29999 - memmin].hh.rh != 0)
	printnl(368);
    }
    showbox(mem[nest[p].headfield - memmin].hh.rh);
    /*219:*/
    switch (abs(m) / 101) {

    case 0:
      printnl(369);
      if (a.int_ <= -65536000L)
	print(370L);
      else
	printscaled(a.int_);
      if (nest[p].pgfield != 0) {
	print(371L);
	printint(nest[p].pgfield);
	print(372L);
	if (nest[p].pgfield != 1)
	  printchar(115);
      }
      break;

    case 1:
      printnl(373);
      printint((long)a.hh.UU.lh);
      if (m > 0) {
	if (a.hh.rh > 0) {
	  print(374L);
	  printint((long)a.hh.rh);
	}
      }
      break;

    case 2:
      if (a.int_ != 0) {
	print(375L);
	showbox((int)a.int_);
      }
      break;
    }/*:219*/
  }
}


/*:218*/
/*237:*/
Static Void printparam(n)
long n;
{
  switch (n) {

  case 0:
    printesc(420);
    break;

  case 1:
    printesc(421);
    break;

  case 2:
    printesc(422);
    break;

  case 3:
    printesc(423);
    break;

  case 4:
    printesc(424);
    break;

  case 5:
    printesc(425);
    break;

  case 6:
    printesc(426);
    break;

  case 7:
    printesc(427);
    break;

  case 8:
    printesc(428);
    break;

  case 9:
    printesc(429);
    break;

  case 10:
    printesc(430);
    break;

  case 11:
    printesc(431);
    break;

  case 12:
    printesc(432);
    break;

  case 13:
    printesc(433);
    break;

  case 14:
    printesc(434);
    break;

  case 15:
    printesc(435);
    break;

  case 16:
    printesc(436);
    break;

  case 17:
    printesc(437);
    break;

  case 18:
    printesc(438);
    break;

  case 19:
    printesc(439);
    break;

  case 20:
    printesc(440);
    break;

  case 21:
    printesc(441);
    break;

  case 22:
    printesc(442);
    break;

  case 23:
    printesc(443);
    break;

  case 24:
    printesc(444);
    break;

  case 25:
    printesc(445);
    break;

  case 26:
    printesc(446);
    break;

  case 27:
    printesc(447);
    break;

  case 28:
    printesc(448);
    break;

  case 29:
    printesc(449);
    break;

  case 30:
    printesc(450);
    break;

  case 31:
    printesc(451);
    break;

  case 32:
    printesc(452);
    break;

  case 33:
    printesc(453);
    break;

  case 34:
    printesc(454);
    break;

  case 35:
    printesc(455);
    break;

  case 36:
    printesc(456);
    break;

  case 37:
    printesc(457);
    break;

  case 38:
    printesc(458);
    break;

  case 39:
    printesc(459);
    break;

  case 40:
    printesc(460);
    break;

  case 41:
    printesc(461);
    break;

  case 42:
    printesc(462);
    break;

  case 43:
    printesc(463);
    break;

  case 44:
    printesc(464);
    break;

  case 45:
    printesc(465);
    break;

  case 46:
    printesc(466);
    break;

  case 47:
    printesc(467);
    break;

  case 48:
    printesc(468);
    break;

  case 49:
    printesc(469);
    break;

  case 50:
    printesc(470);
    break;

  case 51:
    printesc(471);
    break;

  case 52:
    printesc(472);
    break;

  case 53:
    printesc(473);
    break;

  case 54:
    printesc(474);
    break;

  default:
    print(475L);
    break;
  }
}


/*:237*/
/*241:*/
Static Void fixdateandtime()
{
  systime = 720;
  sysday = 4;
  sysmonth = 7;
  sysyear = 1776;
  eqtb[5282].int_ = systime;
  eqtb[5283].int_ = sysday;
  eqtb[5284].int_ = sysmonth;
  eqtb[5285].int_ = sysyear;
}


/*:241*/
/*245:*/
Static Void begindiagnostic()
{
  oldsetting = selector;
  if (eqtb[5291].int_ > 0 || selector != 19)
    return;
  selector--;
  if (history == 0)
    history = 1;
}


Static Void enddiagnostic(blankline)
boolean blankline;
{
  printnl(338);
  if (blankline)
    println();
  selector = oldsetting;
}


/*:245*/
/*247:*/
Static Void printlengthparam(n)
long n;
{
  switch (n) {

  case 0:
    printesc(478);
    break;

  case 1:
    printesc(479);
    break;

  case 2:
    printesc(480);
    break;

  case 3:
    printesc(481);
    break;

  case 4:
    printesc(482);
    break;

  case 5:
    printesc(483);
    break;

  case 6:
    printesc(484);
    break;

  case 7:
    printesc(485);
    break;

  case 8:
    printesc(486);
    break;

  case 9:
    printesc(487);
    break;

  case 10:
    printesc(488);
    break;

  case 11:
    printesc(489);
    break;

  case 12:
    printesc(490);
    break;

  case 13:
    printesc(491);
    break;

  case 14:
    printesc(492);
    break;

  case 15:
    printesc(493);
    break;

  case 16:
    printesc(494);
    break;

  case 17:
    printesc(495);
    break;

  case 18:
    printesc(496);
    break;

  case 19:
    printesc(497);
    break;

  case 20:
    printesc(498);
    break;

  default:
    print(499L);
    break;
  }
}


/*:247*/
/*252:*/
/*298:*/
Static Void printcmdchr(cmd, chrcode)
quarterword cmd;
halfword chrcode;
{
  switch (cmd) {

  case 1:
    print(557L);
    print((long)chrcode);
    break;

  case 2:
    print(558L);
    print((long)chrcode);
    break;

  case 3:
    print(559L);
    print((long)chrcode);
    break;

  case 6:
    print(560L);
    print((long)chrcode);
    break;

  case 7:
    print(561L);
    print((long)chrcode);
    break;

  case 8:
    print(562L);
    print((long)chrcode);
    break;

  case 9:
    print(563L);
    break;

  case 10:
    print(564L);
    print((long)chrcode);
    break;

  case 11:
    print(565L);
    print((long)chrcode);
    break;

  case 12:
    print(566L);
    print((long)chrcode);
    break;

  /*227:*/
  case 75:
  case 76:
    if (chrcode < 2900)
      printskipparam(chrcode - 2882L);
    else if (chrcode < 3156) {
      printesc(395);
      printint(chrcode - 2900L);
    } else {
      printesc(396);
      printint(chrcode - 3156L);
    }
    break;

  /*:227*/
  /*231:*/
  case 72:
    if (chrcode >= 3422) {
      printesc(407);
      printint(chrcode - 3422L);
    } else {
      switch (chrcode) {

      case 3413:
	printesc(398);
	break;

      case 3414:
	printesc(399);
	break;

      case 3415:
	printesc(400);
	break;

      case 3416:
	printesc(401);
	break;

      case 3417:
	printesc(402);
	break;

      case 3418:
	printesc(403);
	break;

      case 3419:
	printesc(404);
	break;

      case 3420:
	printesc(405);
	break;

      default:
	printesc(406);
	break;
      }
    }
    break;

  /*:231*/
  /*239:*/
  case 73:
    if (chrcode < 5318)
      printparam(chrcode - 5263L);
    else {
      printesc(476);
      printint(chrcode - 5318L);
    }
    break;

  /*:239*/
  /*249:*/
  case 74:
    if (chrcode < 5851)
      printlengthparam(chrcode - 5830L);
    else {
      printesc(500);
      printint(chrcode - 5851L);
    }
    break;

  /*:249*/
  /*266:*/
  case 45:
    printesc(508);
    break;

  case 90:
    printesc(509);
    break;

  case 40:
    printesc(510);
    break;

  case 41:
    printesc(511);
    break;

  case 77:
    printesc(519);
    break;

  case 61:
    printesc(512);
    break;

  case 42:
    printesc(531);
    break;

  case 16:
    printesc(513);
    break;

  case 107:
    printesc(504);
    break;

  case 88:
    printesc(518);
    break;

  case 15:
    printesc(514);
    break;

  case 92:
    printesc(515);
    break;

  case 67:
    printesc(505);
    break;

  case 62:
    printesc(516);
    break;

  case 64:
    printesc(32);
    break;

  case 102:
    printesc(517);
    break;

  case 32:
    printesc(520);
    break;

  case 36:
    printesc(521);
    break;

  case 39:
    printesc(522);
    break;

  case 37:
    printesc(330);
    break;

  case 44:
    printesc(47);
    break;

  case 18:
    printesc(351);
    break;

  case 46:
    printesc(523);
    break;

  case 17:
    printesc(524);
    break;

  case 54:
    printesc(525);
    break;

  case 91:
    printesc(526);
    break;

  case 34:
    printesc(527);
    break;

  case 65:
    printesc(528);
    break;

  case 103:
    printesc(529);
    break;

  case 55:
    printesc(335);
    break;

  case 63:
    printesc(530);
    break;

  case 66:
    printesc(533);
    break;

  case 96:
    printesc(534);
    break;

  case 0:
    printesc(535);
    break;

  case 98:
    printesc(536);
    break;

  case 80:
    printesc(532);
    break;

  case 84:
    printesc(408);
    break;

  case 109:
    printesc(537);
    break;

  case 71:
    printesc(407);
    break;

  case 38:
    printesc(352);
    break;

  case 33:
    printesc(538);
    break;

  case 56:
    printesc(539);
    break;

  case 35:
    printesc(540);
    break;

  /*:266*/
  /*335:*/
  case 13:
    printesc(597);
    break;

  /*:335*/
  /*377:*/
  case 104:
    if (chrcode == 0)
      printesc(629);
    else
      printesc(630);
    break;

  /*:377*/
  /*385:*/
  case 110:
    switch (chrcode) {

    case 1:
      printesc(632);
      break;

    case 2:
      printesc(633);
      break;

    case 3:
      printesc(634);
      break;

    case 4:
      printesc(635);
      break;

    default:
      printesc(631);
      break;
    }
    break;

  /*:385*/
  /*412:*/
  case 89:
    if (chrcode == 0)
      printesc(476);
    else if (chrcode == 1)
      printesc(500);
    else if (chrcode == 2)
      printesc(395);
    else
      printesc(396);
    break;

  /*:412*/
  /*417:*/
  case 79:
    if (chrcode == 1)
      printesc(669);
    else
      printesc(668);
    break;

  case 82:
    if (chrcode == 0)
      printesc(670);
    else
      printesc(671);
    break;

  case 83:
    if (chrcode == 1)
      printesc(672);
    else if (chrcode == 3)
      printesc(673);
    else
      printesc(674);
    break;

  case 70:
    switch (chrcode) {

    case 0:
      printesc(675);
      break;

    case 1:
      printesc(676);
      break;

    case 2:
      printesc(677);
      break;

    case 3:
      printesc(678);
      break;

    default:
      printesc(679);
      break;
    }
    break;

  /*:417*/
  /*469:*/
  case 108:
    switch (chrcode) {

    case 0:
      printesc(735);
      break;

    case 1:
      printesc(736);
      break;

    case 2:
      printesc(737);
      break;

    case 3:
      printesc(738);
      break;

    case 4:
      printesc(739);
      break;

    default:
      printesc(740);
      break;
    }
    break;

  /*:469*/
  /*488:*/
  case 105:
    switch (chrcode) {

    case 1:
      printesc(758);
      break;

    case 2:
      printesc(759);
      break;

    case 3:
      printesc(760);
      break;

    case 4:
      printesc(761);
      break;

    case 5:
      printesc(762);
      break;

    case 6:
      printesc(763);
      break;

    case 7:
      printesc(764);
      break;

    case 8:
      printesc(765);
      break;

    case 9:
      printesc(766);
      break;

    case 10:
      printesc(767);
      break;

    case 11:
      printesc(768);
      break;

    case 12:
      printesc(769);
      break;

    case 13:
      printesc(770);
      break;

    case 14:
      printesc(771);
      break;

    case 15:
      printesc(772);
      break;

    case 16:
      printesc(773);
      break;

    default:
      printesc(757);
      break;
    }
    break;

  /*:488*/
  /*492:*/
  case 106:
    if (chrcode == 2)
      printesc(774);
    else if (chrcode == 4)
      printesc(775);
    else
      printesc(776);
    break;

  /*:492*/
  /*781:*/
  case 4:
    if (chrcode == 256)
      printesc(898);
    else {
      print(902L);
      print((long)chrcode);
    }
    break;

  case 5:
    if (chrcode == 257)
      printesc(899);
    else
      printesc(900);
    break;

  /*:781*/
  /*984:*/
  case 81:
    switch (chrcode) {

    case 0:
      printesc(970);
      break;

    case 1:
      printesc(971);
      break;

    case 2:
      printesc(972);
      break;

    case 3:
      printesc(973);
      break;

    case 4:
      printesc(974);
      break;

    case 5:
      printesc(975);
      break;

    case 6:
      printesc(976);
      break;

    default:
      printesc(977);
      break;
    }
    break;

  /*:984*/
  /*1053:*/
  case 14:
    if (chrcode == 1)
      printesc(1026);
    else
      printesc(1025);
    break;

  /*:1053*/
  /*1059:*/
  case 26:
    switch (chrcode) {

    case 4:
      printesc(1027);
      break;

    case 0:
      printesc(1028);
      break;

    case 1:
      printesc(1029);
      break;

    case 2:
      printesc(1030);
      break;

    default:
      printesc(1031);
      break;
    }
    break;

  case 27:
    switch (chrcode) {

    case 4:
      printesc(1032);
      break;

    case 0:
      printesc(1033);
      break;

    case 1:
      printesc(1034);
      break;

    case 2:
      printesc(1035);
      break;

    default:
      printesc(1036);
      break;
    }
    break;

  case 28:
    printesc(336);
    break;

  case 29:
    printesc(340);
    break;

  case 30:
    printesc(342);
    break;

  /*:1059*/
  /*1072:*/
  case 21:
    if (chrcode == 1)
      printesc(1054);
    else
      printesc(1055);
    break;

  case 22:
    if (chrcode == 1)
      printesc(1056);
    else
      printesc(1057);
    break;

  case 20:
    switch (chrcode) {

    case 0:
      printesc(409);
      break;

    case 1:
      printesc(1058);
      break;

    case 2:
      printesc(1059);
      break;

    case 3:
      printesc(965);
      break;

    case 4:
      printesc(1060);
      break;

    case 5:
      printesc(967);
      break;

    default:
      printesc(1061);
      break;
    }
    break;

  case 31:
    if (chrcode == 100)
      printesc(1063);
    else if (chrcode == 101)
      printesc(1064);
    else if (chrcode == 102)
      printesc(1065);
    else
      printesc(1062);
    break;

  /*:1072*/
  /*1089:*/
  case 43:
    if (chrcode == 0)
      printesc(1081);
    else
      printesc(1080);
    break;

  /*:1089*/
  /*1108:*/
  case 25:
    if (chrcode == 10)
      printesc(1092);
    else if (chrcode == 11)
      printesc(1091);
    else
      printesc(1090);
    break;

  case 23:
    if (chrcode == 1)
      printesc(1094);
    else
      printesc(1093);
    break;

  case 24:
    if (chrcode == 1)
      printesc(1096);
    else
      printesc(1095);
    break;

  /*:1108*/
  /*1115:*/
  case 47:
    if (chrcode == 1)
      printesc(45);
    else
      printesc(349);
    break;

  /*:1115*/
  /*1143:*/
  case 48:
    if (chrcode == 1)
      printesc(1128);
    else
      printesc(1127);
    break;

  /*:1143*/
  /*1157:*/
  case 50:
    switch (chrcode) {

    case 16:
      printesc(866);
      break;

    case 17:
      printesc(867);
      break;

    case 18:
      printesc(868);
      break;

    case 19:
      printesc(869);
      break;

    case 20:
      printesc(870);
      break;

    case 21:
      printesc(871);
      break;

    case 22:
      printesc(872);
      break;

    case 23:
      printesc(873);
      break;

    case 26:
      printesc(875);
      break;

    default:
      printesc(874);
      break;
    }
    break;

  case 51:   /*:1157*/
    if (chrcode == 1)
      printesc(878);
    else if (chrcode == 2)
      printesc(879);
    else
      printesc(1129);
    break;
    /*1170:*/

  case 53:
    printstyle((long)chrcode);
    break;

  /*:1170*/
  /*1179:*/
  case 52:
    switch (chrcode) {

    case 1:
      printesc(1148);
      break;

    case 2:
      printesc(1149);
      break;

    case 3:
      printesc(1150);
      break;

    case 4:
      printesc(1151);
      break;

    case 5:
      printesc(1152);
      break;

    default:
      printesc(1147);
      break;
    }
    break;

  /*:1179*/
  /*1189:*/
  case 49:
    if (chrcode == 30)
      printesc(876);
    else
      printesc(877);
    break;

  /*:1189*/
  /*1209:*/
  case 93:
    if (chrcode == 1)
      printesc(1171);
    else if (chrcode == 2)
      printesc(1172);
    else
      printesc(1173);
    break;

  case 97:
    if (chrcode == 0)
      printesc(1174);
    else if (chrcode == 1)
      printesc(1175);
    else if (chrcode == 2)
      printesc(1176);
    else
      printesc(1177);
    break;

  /*:1209*/
  /*1220:*/
  case 94:
    if (chrcode != 0)
      printesc(1192);
    else
      printesc(1191);
    break;

  /*:1220*/
  /*1223:*/
  case 95:
    switch (chrcode) {

    case 0:
      printesc(1193);
      break;

    case 1:
      printesc(1194);
      break;

    case 2:
      printesc(1195);
      break;

    case 3:
      printesc(1196);
      break;

    case 4:
      printesc(1197);
      break;

    case 5:
      printesc(1198);
      break;

    default:
      printesc(1199);
      break;
    }
    break;

  case 68:
    printesc(513);
    printhex((long)chrcode);
    break;

  case 69:
    printesc(524);
    printhex((long)chrcode);
    break;

  /*:1223*/
  /*1231:*/
  case 85:
    if (chrcode == 3983)
      printesc(415);
    else if (chrcode == 5007)
      printesc(419);
    else if (chrcode == 4239)
      printesc(416);
    else if (chrcode == 4495)
      printesc(417);
    else if (chrcode == 4751)
      printesc(418);
    else
      printesc(477);
    break;

  case 86:
    printsize(chrcode - 3935L);
    break;

  /*:1231*/
  /*1251:*/
  case 99:
    if (chrcode == 1)
      printesc(953);
    else
      printesc(941);
    break;

  /*:1251*/
  /*1255:*/
  case 78:
    if (chrcode == 0)
      printesc(1217);
    else
      printesc(1218);
    break;

  /*:1255*/
  /*1261:*/
  case 87:
    print(1226L);
    slowprint((long)fontname[chrcode]);
    if (fontsize[chrcode] != fontdsize[chrcode]) {
      print(741L);
      printscaled(fontsize[chrcode]);
      print(397L);
    }
    break;

  /*:1261*/
  /*1263:*/
  case 100:
    switch (chrcode) {

    case 0:
      printesc(274);
      break;

    case 1:
      printesc(275);
      break;

    case 2:
      printesc(276);
      break;

    default:
      printesc(1227);
      break;
    }
    break;

  /*:1263*/
  /*1273:*/
  case 60:
    if (chrcode == 0)
      printesc(1229);
    else
      printesc(1228);
    break;

  /*:1273*/
  /*1278:*/
  case 58:
    if (chrcode == 0)
      printesc(1230);
    else
      printesc(1231);
    break;

  /*:1278*/
  /*1287:*/
  case 57:
    if (chrcode == 4239)
      printesc(1237);
    else
      printesc(1238);
    break;

  /*:1287*/
  /*1292:*/
  case 19:   /*:1292*/
    switch (chrcode) {

    case 1:
      printesc(1240);
      break;

    case 2:
      printesc(1241);
      break;

    case 3:
      printesc(1242);
      break;

    default:
      printesc(1239);
      break;
    }
    break;
    /*1295:*/

  case 101:
    print(1249L);
    break;

  case 111:
    print(1250L);
    break;

  case 112:
    printesc(1251);
    break;

  case 113:
    printesc(1252);
    break;

  case 114:
    printesc(1171);
    printesc(1252);
    break;

  case 115:
    printesc(1253);
    break;

  /*:1295*/
  /*1346:*/
  case 59:   /*:1346*/
    switch (chrcode) {

    case 0:
      printesc(1285);
      break;

    case 1:
      printesc(594);
      break;

    case 2:
      printesc(1286);
      break;

    case 3:
      printesc(1287);
      break;

    case 4:
      printesc(1288);
      break;

    case 5:
      printesc(1289);
      break;

    default:
      print(1290L);
      break;
    }
    break;

  default:
    print(567L);
    break;
  }
}


/*:298*/
/*procedure showeqtb(n:halfword);
begin if n<1 then printchar(63)else if n<2882 then[223:]begin sprintcs(n
);printchar(61);printcmdchr(eqtb[n].hh.b0,eqtb[n].hh.rh);
if eqtb[n].hh.b0>=111 then begin printchar(58);
showtokenlist(mem[eqtb[n].hh.rh].hh.rh,0,32);end;
end[:223]else if n<3412 then[229:]if n<2900 then begin printskipparam(n
-2882);printchar(61);
if n<2897 then printspec(eqtb[n].hh.rh,397)else printspec(eqtb[n].hh.rh,
337);end else if n<3156 then begin printesc(395);printint(n-2900);
printchar(61);printspec(eqtb[n].hh.rh,397);end else begin printesc(396);
printint(n-3156);printchar(61);printspec(eqtb[n].hh.rh,337);
end[:229]else if n<5263 then[233:]if n=3412 then begin printesc(408);
printchar(61);
if eqtb[3412].hh.rh=0 then printchar(48)else printint(mem[eqtb[3412].hh.
rh].hh.lh);end else if n<3422 then begin printcmdchr(72,n);
printchar(61);
if eqtb[n].hh.rh<>0 then showtokenlist(mem[eqtb[n].hh.rh].hh.rh,0,32);
end else if n<3678 then begin printesc(407);printint(n-3422);
printchar(61);
if eqtb[n].hh.rh<>0 then showtokenlist(mem[eqtb[n].hh.rh].hh.rh,0,32);
end else if n<3934 then begin printesc(409);printint(n-3678);
printchar(61);
if eqtb[n].hh.rh=0 then print(410)else begin depththreshold:=0;
breadthmax:=1;shownodelist(eqtb[n].hh.rh);end;
end else if n<3983 then[234:]begin if n=3934 then print(411)else if n<
3951 then begin printesc(412);printint(n-3935);
end else if n<3967 then begin printesc(413);printint(n-3951);
end else begin printesc(414);printint(n-3967);end;printchar(61);
printesc(hash[2624+eqtb[n].hh.rh].rh);
end[:234]else[235:]if n<5007 then begin if n<4239 then begin printesc(
415);printint(n-3983);end else if n<4495 then begin printesc(416);
printint(n-4239);end else if n<4751 then begin printesc(417);
printint(n-4495);end else begin printesc(418);printint(n-4751);end;
printchar(61);printint(eqtb[n].hh.rh);end else begin printesc(419);
printint(n-5007);printchar(61);printint(eqtb[n].hh.rh-0);
end[:235][:233]else if n<5830 then[242:]begin if n<5318 then printparam(
n-5263)else if n<5574 then begin printesc(476);printint(n-5318);
end else begin printesc(477);printint(n-5574);end;printchar(61);
printint(eqtb[n].int);
end[:242]else if n<=6106 then[251:]begin if n<5851 then printlengthparam
(n-5830)else begin printesc(500);printint(n-5851);end;printchar(61);
printscaled(eqtb[n].int);print(397);end[:251]else printchar(63);end;*/
/*:252*/
/*259:*/
Static halfword idlookup(j, l)
long j, l;
{   /*261:*/
  long h, d;
  halfword p, k;

  h = buffer[j];
  for (k = j + 1; k <= j + l - 1; k++) {   /*:261*/
    h += h + buffer[k];
    while (h >= 1777)
      h -= 1777;
  }
  p = h + 514;
  while (true) {
    if (hash[p-514].rh > 0) {
      if (strstart[hash[p-514].rh + 1] - strstart[hash[p-514].rh] == l) {
	if (streqbuf(hash[p-514].rh, j))
	  goto _L40;
      }
    }
    if (hash[p-514].UU.lh == 0) {
      if (nonewcontrolsequence)
	p = 2881;
      else {
	/*260:*/
	if (hash[p-514].rh > 0) {
	  do {
	    if (hashused == 514)
	      overflow(503, 2100L);
	    hashused--;
	  } while (hash[hashused-514].rh != 0);
	  hash[p-514].UU.lh = hashused;
	  p = hashused;
	}
	if (poolptr + l > poolsize)
	  overflow(257, (long)(poolsize - initpoolptr));
	d = poolptr - strstart[strptr];
	while (poolptr > strstart[strptr]) {
	  poolptr--;
	  strpool[poolptr + l] = strpool[poolptr];
	}
	for (k = j; k <= j + l - 1; k++) {
	  strpool[poolptr] = buffer[k];
	  poolptr++;
	}
	hash[p-514].rh = makestring();
	poolptr += d;
	/*cscount:=cscount+1;*/
      }
      /*:260*/
      goto _L40;
    }
    p = hash[p-514].UU.lh;
  }
_L40:
  return p;
}


/*:259*/
/*264:*/
Static Void primitive(s, c, o)
strnumber s;
quarterword c;
halfword o;
{
  poolpointer k;
  smallnumber j, l;

  if (s < 256)
    curval = s + 257;
  else {
    k = strstart[s];
    l = strstart[s+1] - k;
    for (j = 0; j <= l - 1; j++)
      buffer[j] = strpool[k + j];
    curval = idlookup(0L, (long)l);
    strptr--;
    poolptr = strstart[strptr];
    hash[curval-514].rh = s;
  }
  eqtb[curval-1].hh.UU.U2.b1 = 1;
  eqtb[curval-1].hh.UU.U2.b0 = c;
  eqtb[curval-1].hh.rh = o;
}


/*:264*/
/*274:*/
Static Void newsavelevel(c)
groupcode c;
{
  if (saveptr > maxsavestack) {
    maxsavestack = saveptr;
    if (maxsavestack > savesize - 6)
      overflow(541, (long)savesize);
  }
  savestack[saveptr].hh.UU.U2.b0 = 3;
  savestack[saveptr].hh.UU.U2.b1 = curgroup;
  savestack[saveptr].hh.rh = curboundary;
  if (curlevel == 255)
    overflow(542, 255L);
  curboundary = saveptr;
  curlevel++;
  saveptr++;
  curgroup = c;
}


/*:274*/
/*275:*/
Static Void eqdestroy(w)
memoryword w;
{
  halfword q;

  switch (w.hh.UU.U2.b0) {

  case 111:
  case 112:
  case 113:
  case 114:
    deletetokenref(w.hh.rh);
    break;

  case 117:
    deleteglueref(w.hh.rh);
    break;

  case 118:
    q = w.hh.rh;
    if (q != 0)
      freenode(q, mem[q - memmin].hh.UU.lh + mem[q - memmin].hh.UU.lh + 1);
    break;

  case 119:
    flushnodelist(w.hh.rh);
    break;
  }
}


/*:275*/
/*276:*/
Static Void eqsave(p, l)
halfword p;
quarterword l;
{
  if (saveptr > maxsavestack) {
    maxsavestack = saveptr;
    if (maxsavestack > savesize - 6)
      overflow(541, (long)savesize);
  }
  if (l == 0)
    savestack[saveptr].hh.UU.U2.b0 = 1;
  else {
    savestack[saveptr] = eqtb[p-1];
    saveptr++;
    savestack[saveptr].hh.UU.U2.b0 = 0;
  }
  savestack[saveptr].hh.UU.U2.b1 = l;
  savestack[saveptr].hh.rh = p;
  saveptr++;
}


/*:276*/
/*277:*/
Static Void eqdefine(p, t, e)
halfword p;
quarterword t;
halfword e;
{
  if (eqtb[p-1].hh.UU.U2.b1 == curlevel)
    eqdestroy(eqtb[p-1]);
  else if (curlevel > 1)
    eqsave(p, eqtb[p-1].hh.UU.U2.b1);
  eqtb[p-1].hh.UU.U2.b1 = curlevel;
  eqtb[p-1].hh.UU.U2.b0 = t;
  eqtb[p-1].hh.rh = e;
}


/*:277*/
/*278:*/
Static Void eqworddefine(p, w)
halfword p;
long w;
{
  if (xeqlevel[p-5263] != curlevel) {
    eqsave(p, xeqlevel[p-5263]);
    xeqlevel[p-5263] = curlevel;
  }
  eqtb[p-1].int_ = w;
}


/*:278*/
/*279:*/
Static Void geqdefine(p, t, e)
halfword p;
quarterword t;
halfword e;
{
  eqdestroy(eqtb[p-1]);
  eqtb[p-1].hh.UU.U2.b1 = 1;
  eqtb[p-1].hh.UU.U2.b0 = t;
  eqtb[p-1].hh.rh = e;
}


Static Void geqworddefine(p, w)
halfword p;
long w;
{
  eqtb[p-1].int_ = w;
  xeqlevel[p-5263] = 1;
}


/*:279*/
/*280:*/
Static Void saveforafter(t)
halfword t;
{
  if (curlevel <= 1)
    return;
  if (saveptr > maxsavestack) {
    maxsavestack = saveptr;
    if (maxsavestack > savesize - 6)
      overflow(541, (long)savesize);
  }
  savestack[saveptr].hh.UU.U2.b0 = 2;
  savestack[saveptr].hh.UU.U2.b1 = 0;
  savestack[saveptr].hh.rh = t;
  saveptr++;
}


/*:280*/
/*281:*/
/*284:*/
/*procedure restoretrace(p:halfword;s:strnumber);
begin begindiagnostic;printchar(123);print(s);printchar(32);showeqtb(p);
printchar(125);enddiagnostic(false);end;*/
/*:284*/
Static Void backinput PV();


Static Void unsave()
{
  halfword p;
  quarterword l;
  halfword t;

  if (curlevel <= 1) {
    confusion(543);
    return;
  }
  curlevel--;
  /*282:*/
  while (true) {
    saveptr--;
    if (savestack[saveptr].hh.UU.U2.b0 == 3)
      goto _L30;
    p = savestack[saveptr].hh.rh;
    if (savestack[saveptr].hh.UU.U2.b0 == 2) {   /*326:*/
      t = curtok;
      curtok = p;
      backinput();
      curtok = t;
      continue;
    }
    /*:326*/
    if (savestack[saveptr].hh.UU.U2.b0 == 0) {
      l = savestack[saveptr].hh.UU.U2.b1;
      saveptr--;
    } else
      savestack[saveptr] = eqtb[2880];
    /*283:*/
    if (p < 5263) {
      if (eqtb[p-1].hh.UU.U2.b1 == 1)
	eqdestroy(savestack[saveptr]);
	    /*if eqtb[5300].int>0 then restoretrace(p,544);*/
      else {
	eqdestroy(eqtb[p-1]);
	eqtb[p-1] = savestack[saveptr];
	/*if eqtb[5300].int>0 then restoretrace(p,545);*/
      }
    } else if (xeqlevel[p-5263] != 1) {
      eqtb[p-1] = savestack[saveptr];
      xeqlevel[p-5263] = l;
	  /*if eqtb[5300].int>0 then restoretrace(p,545);*/
      /*if eqtb[5300].int>0 then restoretrace(p,544);*/
      /*:283*/
    }
  }
_L30:
  curgroup = savestack[saveptr].hh.UU.U2.b1;
  curboundary = savestack[saveptr].hh.rh;   /*:282*/
}


/*:281*/
/*288:*/
Static Void preparemag()
{
  if (magset > 0 && eqtb[5279].int_ != magset) {
    printnl(262);
    print(547L);
    printint(eqtb[5279].int_);
    print(548L);
    printnl(549);
    helpptr = 2;
    helpline[1] = 550;
    helpline[0] = 551;
    interror(magset);
    geqworddefine(5280, magset);
  }
  if (eqtb[5279].int_ <= 0 || eqtb[5279].int_ > 32768L) {
    printnl(262);
    print(552L);
    helpptr = 1;
    helpline[0] = 553;
    interror(eqtb[5279].int_);
    geqworddefine(5280, 1000L);
  }
  magset = eqtb[5279].int_;
}


/*:288*/
/*295:*/
Static Void tokenshow(p)
halfword p;
{
  if (p != 0)
    showtokenlist((long)mem[p - memmin].hh.rh, 0L, 10000000L);
}


/*:295*/
/*296:*/
Static Void printmeaning()
{
  printcmdchr(curcmd, curchr);
  if (curcmd >= 111) {
    printchar(58);
    println();
    tokenshow(curchr);
    return;
  }
  if (curcmd != 110)
    return;
  printchar(58);
  println();
  tokenshow(curmark[curchr]);
}


/*:296*/
/*299:*/
Static Void showcurcmdchr()
{
  begindiagnostic();
  printnl(123);
  if (curlist.modefield != shownmode) {
    printmode((long)curlist.modefield);
    print(568L);
    shownmode = curlist.modefield;
  }
  printcmdchr(curcmd, curchr);
  printchar(125);
  enddiagnostic(false);
}


/*:299*/
/*311:*/
Static Void showcontext()
{
  char oldsetting;
  long nn = -1;
  boolean bottomline = false;
  /*315:*/
  short i;
  short j;
  char l;
  long m;
  char n;
  long p, q, FORLIM;

  /*:315*/
  baseptr = inputptr;
  inputstack[baseptr] = curinput;
  while (true) {
    curinput = inputstack[baseptr];
    if (curinput.statefield != 0) {
      if (curinput.namefield > 17 || baseptr == 0)
	bottomline = true;
    }
    if (baseptr == inputptr || bottomline || nn < eqtb[5316].int_) {
	  /*312:*/
	    if (baseptr == inputptr || curinput.statefield != 0 ||
		curinput.indexfield != 3 || curinput.locfield != 0) {
	tally = 0;
	oldsetting = selector;
	if (curinput.statefield != 0) {   /*313:*/
	  if (curinput.namefield <= 17) {
	    if (curinput.namefield == 0) {
	      if (baseptr == 0)
		printnl(574);
	      else
		printnl(575);
	    } else {
	      printnl(576);
	      if (curinput.namefield == 17)
		printchar(42);
	      else
		printint(curinput.namefield - 1L);
	      printchar(62);
	    }
	  } else {
	    printnl(577);
	    printint(line);
	  }
	  /*:313*/
	  printchar(32);   /*318:*/
	  l = tally;
	  tally = 0;
	  selector = 20;
	  trickcount = 1000000L;
	  if (buffer[curinput.limitfield] == eqtb[5310].int_)
	    j = curinput.limitfield;
	  else
	    j = curinput.limitfield + 1;
	  if (j > 0) {
	    for (i = curinput.startfield; i <= j - 1; i++) {
	      if (i == curinput.locfield) {
		firstcount = tally;
		trickcount = tally + errorline - halferrorline + 1;
		if (trickcount < errorline)
		  trickcount = errorline;
	      }
	      print((long)buffer[i]);
	    }  /*:318*/
	  }
	} else {
	  switch (curinput.indexfield) {

	  case 0:
	    printnl(578);
	    break;

	  case 1:
	  case 2:
	    printnl(579);
	    break;

	  case 3:
	    if (curinput.locfield == 0)
	      printnl(580);
	    else
	      printnl(581);
	    break;

	  case 4:
	    printnl(582);
	    break;

	  case 5:
	    println();
	    printcs((long)curinput.namefield);
	    break;

	  case 6:
	    printnl(583);
	    break;

	  case 7:
	    printnl(584);
	    break;

	  case 8:
	    printnl(585);
	    break;

	  case 9:
	    printnl(586);
	    break;

	  case 10:
	    printnl(587);
	    break;

	  case 11:
	    printnl(588);
	    break;

	  case 12:
	    printnl(589);
	    break;

	  case 13:
	    printnl(590);
	    break;

	  case 14:
	    printnl(591);
	    break;

	  case 15:
	    printnl(592);
	    break;

	  default:
	    printnl(63);
	    break;
	  }/*:314*/
	  /*319:*/
	  l = tally;
	  tally = 0;
	  selector = 20;
	  trickcount = 1000000L;
	  if (curinput.indexfield < 5)
	    showtokenlist((long)curinput.startfield, (long)curinput.locfield,
			  100000L);
	  else {
	    showtokenlist((long)mem[curinput.startfield - memmin].hh.rh,
			  (long)curinput.locfield, 100000L);
	    /*:319*/
	  }
	}
	/*314:*/
	selector = oldsetting;
	/*317:*/
	if (trickcount == 1000000L) {
	  firstcount = tally;
	  trickcount = tally + errorline - halferrorline + 1;
	  if (trickcount < errorline)
	    trickcount = errorline;
	}
	if (tally < trickcount)
	  m = tally - firstcount;
	else
	  m = trickcount - firstcount;
	if (l + firstcount <= halferrorline) {
	  p = 0;
	  n = l + firstcount;
	} else {
	  print(277L);
	  p = l + firstcount - halferrorline + 3;
	  n = halferrorline;
	}
	FORLIM = firstcount;
	for (q = p; q < FORLIM; q++)
	  printchar(trickbuf[q % errorline]);
	println();
	for (q = 1; q <= n; q++)
	  printchar(32);
	if (m + n <= errorline)
	  p = firstcount + m;
	else
	  p = firstcount + errorline - n - 3;
	for (q = firstcount; q < p; q++)
	  printchar(trickbuf[q % errorline]);
	if (m + n > errorline)   /*:317*/
	  print(277L);
	nn++;
      }
    }
    /*:312*/
    else if (nn == eqtb[5316].int_) {
      printnl(277);
      nn++;
    }
    if (bottomline)
      goto _L30;
    baseptr--;
  }
_L30:
  curinput = inputstack[inputptr];
}


/*:311*/
/*323:*/
Static Void begintokenlist(p, t)
halfword p;
quarterword t;
{
  if (inputptr > maxinstack) {
    maxinstack = inputptr;
    if (inputptr == stacksize)
      overflow(593, (long)stacksize);
  }
  inputstack[inputptr] = curinput;
  inputptr++;
  curinput.statefield = 0;
  curinput.startfield = p;
  curinput.indexfield = t;
  if (t < 5) {
    curinput.locfield = p;
    return;
  }
  mem[p - memmin].hh.UU.lh++;
  if (t == 5) {
    curinput.limitfield = paramptr;
    return;
  }
  curinput.locfield = mem[p - memmin].hh.rh;
  if (eqtb[5292].int_ <= 1)
    return;
  begindiagnostic();
  printnl(338);
  switch (t) {

  case 14:
    printesc(351);
    break;

  case 15:
    printesc(594);
    break;

  default:
    printcmdchr(72, t + 3407);
    break;
  }
  print(556L);
  tokenshow(p);
  enddiagnostic(false);
}


/*:323*/
/*324:*/
Static Void endtokenlist()
{
  if (curinput.indexfield >= 3) {
    if (curinput.indexfield <= 4)
      flushlist(curinput.startfield);
    else {
      deletetokenref(curinput.startfield);
      if (curinput.indexfield == 5) {
	while (paramptr > curinput.limitfield) {
	  paramptr--;
	  flushlist(paramstack[paramptr]);
	}
      }
    }
  } else if (curinput.indexfield == 1) {
    if (alignstate > 500000L)
      alignstate = 0;
    else
      fatalerror(595);
  }
  inputptr--;
  curinput = inputstack[inputptr];
  if (interrupt != 0)
    pauseforinstructions();
}


/*:324*/
/*325:*/
Static Void backinput()
{
  halfword p;

  while (curinput.statefield == 0 && curinput.locfield == 0 &&
	 curinput.indexfield != 2)
    endtokenlist();
  p = getavail();
  mem[p - memmin].hh.UU.lh = curtok;
  if (curtok < 768) {
    if (curtok < 512)
      alignstate--;
    else
      alignstate++;
  }
  if (inputptr > maxinstack) {
    maxinstack = inputptr;
    if (inputptr == stacksize)
      overflow(593, (long)stacksize);
  }
  inputstack[inputptr] = curinput;
  inputptr++;
  curinput.statefield = 0;
  curinput.startfield = p;
  curinput.indexfield = 3;
  curinput.locfield = p;
}


/*:325*/
/*327:*/
Static Void backerror()
{
  OKtointerrupt = false;
  backinput();
  OKtointerrupt = true;
  error();
}


Static Void inserror()
{
  OKtointerrupt = false;
  backinput();
  curinput.indexfield = 4;
  OKtointerrupt = true;
  error();
}


/*:327*/
/*328:*/
Static Void beginfilereading()
{
  if (inopen == maxinopen)
    overflow(596, (long)maxinopen);
  if (first == bufsize)
    overflow(256, (long)bufsize);
  inopen++;
  if (inputptr > maxinstack) {
    maxinstack = inputptr;
    if (inputptr == stacksize)
      overflow(593, (long)stacksize);
  }
  inputstack[inputptr] = curinput;
  inputptr++;
  curinput.indexfield = inopen;
  linestack[curinput.indexfield - 1] = line;
  curinput.startfield = first;
  curinput.statefield = 1;
  curinput.namefield = 0;
}


/*:328*/
/*329:*/
Static Void endfilereading()
{
  first = curinput.startfield;
  line = linestack[curinput.indexfield - 1];
  if (curinput.namefield > 17)
    aclose(&inputfile[curinput.indexfield - 1]);
  inputptr--;
  curinput = inputstack[inputptr];
  inopen--;
}


/*:329*/
/*330:*/
Static Void clearforerrorprompt()
{
  while (curinput.statefield != 0 && curinput.namefield == 0 &&
	 inputptr > 0 && curinput.locfield > curinput.limitfield)
    endfilereading();
  println();
  breakin(termin, true);
/* p2c: tex.p, line 1399: Warning: Symbol 'BREAKIN' is not defined [221] */
}


/*:330*/
/*336:*/
Static Void checkoutervalidity()
{
  halfword p, q;

  if (scannerstatus == 0)
    return;
  deletionsallowed = false;
  /*337:*/
  if (curcs != 0) {   /*:337*/
    if (curinput.statefield == 0 || curinput.namefield < 1 ||
	curinput.namefield > 17) {
      p = getavail();
      mem[p - memmin].hh.UU.lh = curcs + 4095;
      begintokenlist(p, 3);
    }
    curcmd = 10;
    curchr = 32;
  }
  if (scannerstatus > 1) {   /*338:*/
    runaway();
    if (curcs == 0) {
      printnl(262);
      print(604L);
    } else {
      curcs = 0;
      printnl(262);
      print(605L);
    }
    print(606L);   /*339:*/
    p = getavail();
    switch (scannerstatus) {   /*:339*/

    case 2:
      print(570L);
      mem[p - memmin].hh.UU.lh = 637;
      break;

    case 3:
      print(612L);
      mem[p - memmin].hh.UU.lh = partoken;
      longstate = 113;
      break;

    case 4:
      print(572L);
      mem[p - memmin].hh.UU.lh = 637;
      q = p;
      p = getavail();
      mem[p - memmin].hh.rh = q;
      mem[p - memmin].hh.UU.lh = 6710;
      alignstate = -1000000L;
      break;

    case 5:
      print(573L);
      mem[p - memmin].hh.UU.lh = 637;
      break;
    }
    begintokenlist(p, 4);
    print(607L);
    sprintcs(warningindex);
    helpptr = 4;
    helpline[3] = 608;
    helpline[2] = 609;
    helpline[1] = 610;
    helpline[0] = 611;
    error();
  }
  /*:338*/
  else {
    printnl(262);
    print(598L);
    printcmdchr(105, curif);
    print(599L);
    printint(skipline);
    helpptr = 3;
    helpline[2] = 600;
    helpline[1] = 601;
    helpline[0] = 602;
    if (curcs != 0)
      curcs = 0;
    else
      helpline[2] = 603;
    curtok = 6713;
    inserror();
  }
  deletionsallowed = true;
}


/*:336*/
/*340:*/
Static Void firmuptheline PV();


/*:340*/
/*341:*/
Static Void getnext()
{
  short k;
  halfword t;
  char cat;
  ASCIIcode c, cc;
  char d;

_L20:
  curcs = 0;
  if (curinput.statefield != 0) {   /*343:*/
_L25:
    if (curinput.locfield > curinput.limitfield) {
      curinput.statefield = 33;
      /*360:*/
      if (curinput.namefield > 17) {   /*:362*/
	/*362:*/
	line++;
	first = curinput.startfield;
	if (!forceeof) {
	  if (inputln(&inputfile[curinput.indexfield - 1], true))
	    firmuptheline();
	  else
	    forceeof = true;
	}
	if (forceeof) {
	  printchar(41);
	  openparens--;
	  fflush(termout.f);
	  P_ioresult = 0;
	  forceeof = false;
	  endfilereading();
	  checkoutervalidity();
	  goto _L20;
	}
	if ((unsigned long)eqtb[5310].int_ > 255)
	  curinput.limitfield--;
	else
	  buffer[curinput.limitfield] = eqtb[5310].int_;
	first = curinput.limitfield + 1;
	curinput.locfield = curinput.startfield;
      } else {
	if (curinput.namefield != 0) {
	  curcmd = 0;
	  curchr = 0;
	  goto _L10;
	}
	if (inputptr > 0) {
	  endfilereading();
	  goto _L20;
	}
	if (selector < 18)
	  openlogfile();
	if (interaction > 1) {
	  if ((unsigned long)eqtb[5310].int_ > 255)
	    curinput.limitfield++;
	  if (curinput.limitfield == curinput.startfield)
	    printnl(616);
	  println();
	  first = curinput.startfield;
	  print(42L);
	  terminput();
	  curinput.limitfield = last;
	  if ((unsigned long)eqtb[5310].int_ > 255)
	    curinput.limitfield--;
	  else
	    buffer[curinput.limitfield] = eqtb[5310].int_;
	  first = curinput.limitfield + 1;
	  curinput.locfield = curinput.startfield;
	} else
	  fatalerror(617);
      }
      /*:360*/
      if (interrupt != 0)
	pauseforinstructions();
      goto _L25;
    }
    curchr = buffer[curinput.locfield];
    curinput.locfield++;
_L21:
    curcmd = eqtb[curchr+3982].hh.rh;
    /*344:*/
    switch (curinput.statefield + curcmd) {

    /*345:*/
    case 10:
    case 26:
    case 42:
    case 27:
    case 43:
      /*:345*/
      goto _L25;
      break;

    case 1:
    case 17:
    case 33:   /*354:*/
      if (curinput.locfield > curinput.limitfield)
	curcs = 513;
      else {
_L26:
	k = curinput.locfield;
	curchr = buffer[k];
	cat = eqtb[curchr+3982].hh.rh;
	k++;
	if (cat == 11)
	  curinput.statefield = 17;
	else if (cat == 10)
	  curinput.statefield = 17;
	else
	  curinput.statefield = 1;
	if (cat == 11 && k <= curinput.limitfield) {   /*356:*/
	  do {
	    curchr = buffer[k];
	    cat = eqtb[curchr+3982].hh.rh;
	    k++;
	  } while (cat == 11 && k <= curinput.limitfield);
	  /*355:*/
	  if (buffer[k] == curchr) {   /*:355*/
	    if (cat == 7) {
	      if (k < curinput.limitfield) {
		c = buffer[k+1];
		if (c < 128) {
		  d = 2;
		  if (c >= 48 && c <= 57 || c >= 97 && c <= 102) {
		    if (k + 2 <= curinput.limitfield) {
		      cc = buffer[k+2];
		      if (cc >= 48 && cc <= 57 || cc >= 97 && cc <= 102)
			d++;
		    }
		  }
		  if (d > 2) {
		    if (c <= 57)
		      curchr = c - 48;
		    else
		      curchr = c - 87;
		    if (cc <= 57)
		      curchr = curchr * 16 + cc - 48;
		    else
		      curchr = curchr * 16 + cc - 87;
		    buffer[k-1] = curchr;
		  } else if (c < 64)
		    buffer[k-1] = c + 64;
		  else
		    buffer[k-1] = c - 64;
		  curinput.limitfield -= d;
		  first -= d;
		  while (k <= curinput.limitfield) {
		    buffer[k] = buffer[k + d];
		    k++;
		  }
		  goto _L26;
		}
	      }
	    }
	  }
	  if (cat != 11)
	    k--;
	  if (k > curinput.locfield + 1) {
	    curcs = idlookup((long)curinput.locfield,
			     (long)(k - curinput.locfield));
	    curinput.locfield = k;
	    goto _L40;
	  }
	}
	/*:356*/
	else {
	  if (buffer[k] == curchr) {
	    if (cat == 7) {
	      if (k < curinput.limitfield) {
		c = buffer[k+1];
		if (c < 128) {
		  d = 2;
		  if (c >= 48 && c <= 57 || c >= 97 && c <= 102) {
		    if (k + 2 <= curinput.limitfield) {
		      cc = buffer[k+2];
		      if (cc >= 48 && cc <= 57 || cc >= 97 && cc <= 102)
			d++;
		    }
		  }
		  if (d > 2) {
		    if (c <= 57)
		      curchr = c - 48;
		    else
		      curchr = c - 87;
		    if (cc <= 57)
		      curchr = curchr * 16 + cc - 48;
		    else
		      curchr = curchr * 16 + cc - 87;
		    buffer[k-1] = curchr;
		  } else if (c < 64)
		    buffer[k-1] = c + 64;
		  else
		    buffer[k-1] = c - 64;
		  curinput.limitfield -= d;
		  first -= d;
		  while (k <= curinput.limitfield) {
		    buffer[k] = buffer[k + d];
		    k++;
		  }
		  goto _L26;
		}
	      }
	    }
	  }
	}
	/*355:*/
	/*:355*/
	curcs = buffer[curinput.locfield] + 257;
	curinput.locfield++;
      }
_L40:
      curcmd = eqtb[curcs-1].hh.UU.U2.b0;
      curchr = eqtb[curcs-1].hh.rh;
      if (curcmd >= 113)
	checkoutervalidity();
      break;
      /*:354*/

    case 14:
    case 30:
    case 46:   /*353:*/
      curcs = curchr + 1;
      curcmd = eqtb[curcs-1].hh.UU.U2.b0;
      curchr = eqtb[curcs-1].hh.rh;
      curinput.statefield = 1;
      if (curcmd >= 113)
	checkoutervalidity();
      break;
      /*:353*/

    case 8:
    case 24:
    case 40:   /*352:*/
      if (curchr == buffer[curinput.locfield]) {
	if (curinput.locfield < curinput.limitfield) {
	  c = buffer[curinput.locfield + 1];
	  if (c < 128) {
	    curinput.locfield += 2;
	    if (c >= 48 && c <= 57 || c >= 97 && c <= 102) {
	      if (curinput.locfield <= curinput.limitfield) {
		cc = buffer[curinput.locfield];
		if (cc >= 48 && cc <= 57 || cc >= 97 && cc <= 102) {
		  curinput.locfield++;
		  if (c <= 57)
		    curchr = c - 48;
		  else
		    curchr = c - 87;
		  if (cc <= 57)
		    curchr = curchr * 16 + cc - 48;
		  else
		    curchr = curchr * 16 + cc - 87;
		  goto _L21;
		}
	      }
	    }
	    if (c < 64)
	      curchr = c + 64;
	    else
	      curchr = c - 64;
	    goto _L21;
	  }
	}
      }
      curinput.statefield = 1;
      break;
      /*:352*/

    case 16:
    case 32:
    case 48:   /*346:*/
      printnl(262);
      print(613L);
      helpptr = 2;
      helpline[1] = 614;
      helpline[0] = 615;
      deletionsallowed = false;
      error();
      deletionsallowed = true;
      goto _L20;
      break;
      /*:346*/

    /*347:*/
    case 11:
      /*349:*/
      curinput.statefield = 17;
      curchr = 32;
      break;
      /*:349*/

    case 6:   /*348:*/
      curinput.locfield = curinput.limitfield + 1;
      curcmd = 10;
      curchr = 32;
      break;
      /*:348*/

    case 22:
    case 15:
    case 31:
    case 47:   /*350:*/
      curinput.locfield = curinput.limitfield + 1;
      goto _L25;
      break;
      /*:350*/

    case 38:   /*351:*/
      curinput.locfield = curinput.limitfield + 1;
      curcs = parloc;
      curcmd = eqtb[curcs-1].hh.UU.U2.b0;
      curchr = eqtb[curcs-1].hh.rh;
      if (curcmd >= 113)
	checkoutervalidity();
      break;
      /*:351*/

    case 2:
      alignstate++;
      break;

    case 18:
    case 34:
      curinput.statefield = 1;
      alignstate++;
      break;

    case 3:
      alignstate--;
      break;

    case 19:
    case 35:
      curinput.statefield = 1;
      alignstate--;
      break;

    case 20:
    case 21:
    case 23:
    case 25:
    case 28:
    case 29:
    case 36:
    case 37:
    case 39:
    case 41:
    case 44:
    case 45:
      curinput.statefield = 1;
      break;
      /*:347*/
    }
    /*:344*/
  }
  /*:343*/
  else if (curinput.locfield != 0) {
    t = mem[curinput.locfield - memmin].hh.UU.lh;
    curinput.locfield = mem[curinput.locfield - memmin].hh.rh;
    if (t >= 4095) {
      curcs = t - 4095;
      curcmd = eqtb[curcs-1].hh.UU.U2.b0;
      curchr = eqtb[curcs-1].hh.rh;
      if (curcmd >= 113) {
	if (curcmd == 116) {   /*358:*/
	  curcs = mem[curinput.locfield - memmin].hh.UU.lh - 4095;
	  curinput.locfield = 0;
	  curcmd = eqtb[curcs-1].hh.UU.U2.b0;
	  curchr = eqtb[curcs-1].hh.rh;
	  if (curcmd > 100) {
	    curcmd = 0;
	    curchr = 257;
	  }
	}
	/*:358*/
	else
	  checkoutervalidity();
      }
    } else {
      curcmd = t / 256;
      curchr = t & 255;
      switch (curcmd) {

      case 1:
	alignstate++;
	break;

      case 2:
	alignstate--;
	break;

      case 5:   /*359:*/
	begintokenlist(paramstack[curinput.limitfield + curchr - 1], 0);
	goto _L20;
	break;
	/*:359*/
      }
    }
  } else {
    endtokenlist();
    goto _L20;
    /*:357*/
  }
  /*357:*/
  /*342:*/
  if (curcmd <= 5) {
    if (curcmd >= 4) {
      if (alignstate == 0) {   /*:789*/
	/*789:*/
	if (scannerstatus == 4 || curalign == 0)
	  fatalerror(595);
	curcmd = mem[curalign - memmin + 5].hh.UU.lh;
	mem[curalign - memmin + 5].hh.UU.lh = curchr;
	if (curcmd == 63)
	  begintokenlist(29990, 2);
	else
	  begintokenlist((int)mem[curalign - memmin + 2].int_, 2);
	alignstate = 1000000L;
	goto _L20;
      }
      /*:342*/
    }
  }
_L10: ;
}


/*:341*/
/*363:*/
Static Void firmuptheline()
{
  short k, FORLIM;

  curinput.limitfield = last;
  if (eqtb[5290].int_ <= 0)
    return;
  if (interaction <= 1)
    return;
  println();
  if (curinput.startfield < curinput.limitfield) {
    FORLIM = curinput.limitfield;
    for (k = curinput.startfield; k <= FORLIM - 1; k++)
      print((long)buffer[k]);
  }
  first = curinput.limitfield;
  print(618L);
  terminput();
  if (last <= first)
    return;
  FORLIM = last;
  for (k = first; k <= FORLIM - 1; k++)
    buffer[k + curinput.startfield - first] = buffer[k];
  curinput.limitfield = curinput.startfield + last - first;
}


/*:363*/
/*365:*/
Static Void gettoken()
{
  nonewcontrolsequence = false;
  getnext();
  nonewcontrolsequence = true;
  if (curcs == 0)
    curtok = curcmd * 256 + curchr;
  else
    curtok = curcs + 4095;
}


/*:365*/
/*366:*/
/*389:*/
Static Void macrocall()
{
  halfword r, p, q, s, t, u, v, rbraceptr;
  smallnumber n = 0;
  halfword unbalance, m, refcount;
  smallnumber savescannerstatus;
  halfword savewarningindex;
  ASCIIcode matchchr;

  savescannerstatus = scannerstatus;
  savewarningindex = warningindex;
  warningindex = curcs;
  refcount = curchr;
  r = mem[refcount - memmin].hh.rh;
  if (eqtb[5292].int_ > 0) {   /*401:*/
    begindiagnostic();
    println();
    printcs((long)warningindex);
    tokenshow(refcount);
    enddiagnostic(false);
  }
  /*:401*/
  if (mem[r - memmin].hh.UU.lh != 3584) {   /*391:*/
    scannerstatus = 3;
    unbalance = 0;
    longstate = eqtb[curcs-1].hh.UU.U2.b0;
    if (longstate >= 113)
      longstate -= 2;
    do {
      mem[29997 - memmin].hh.rh = 0;
      if (mem[r - memmin].hh.UU.lh > 3583 || mem[r - memmin].hh.UU.lh < 3328)
	s = 0;
      else {
	matchchr = mem[r - memmin].hh.UU.lh - 3328;
	s = mem[r - memmin].hh.rh;
	r = s;
	p = 29997;
	m = 0;
      }
      /*392:*/
_L22:
      gettoken();
      if (curtok == mem[r - memmin].hh.UU.lh) {   /*394:*/
	r = mem[r - memmin].hh.rh;
	if (mem[r - memmin].hh.UU.lh >= 3328 &&
	    mem[r - memmin].hh.UU.lh <= 3584) {
	  if (curtok < 512)
	    alignstate--;
	  goto _L40;
	} else
	  goto _L22;
      }  /*:394*/
      /*397:*/
      if (s != r) {
	if (s == 0) {   /*:398*/
	  printnl(262);
	  print(650L);
	  sprintcs(warningindex);
	  print(651L);
	  helpptr = 4;
	  helpline[3] = 652;
	  helpline[2] = 653;
	  helpline[1] = 654;
	  helpline[0] = 655;
	  error();
	  goto _L10;
	}
	t = s;
	do {
	  q = getavail();
	  mem[p - memmin].hh.rh = q;
	  mem[q - memmin].hh.UU.lh = mem[t - memmin].hh.UU.lh;
	  p = q;
	  m++;
	  u = mem[t - memmin].hh.rh;
	  v = s;
	  while (true) {
	    if (u == r) {
	      if (curtok != mem[v - memmin].hh.UU.lh)
		goto _L30;
	      else {
		r = mem[v - memmin].hh.rh;
		goto _L22;
	      }
	    }
	    if (mem[u - memmin].hh.UU.lh != mem[v - memmin].hh.UU.lh)
	      goto _L30;
	    u = mem[u - memmin].hh.rh;
	    v = mem[v - memmin].hh.rh;
	  }
_L30:
	  t = mem[t - memmin].hh.rh;
	} while (t != r);
	r = s;
      }
      /*:397*/
      if (curtok == partoken) {
	if (longstate != 112) {   /*396:*/
	  if (longstate == 111) {
	    runaway();
	    printnl(262);
	    print(645L);
	    sprintcs(warningindex);
	    print(646L);
	    helpptr = 3;
	    helpline[2] = 647;
	    helpline[1] = 648;
	    helpline[0] = 649;
	    backerror();
	  }
	  pstack[n] = mem[29997 - memmin].hh.rh;
	  alignstate -= unbalance;
	  for (m = 0; m <= n; m++)
	    flushlist(pstack[m]);
	  goto _L10;
	}  /*:396*/
      }
      if (curtok < 768) {
	if (curtok >= 512) {   /*399:*/
	  backinput();
	  printnl(262);
	  print(637L);
	  sprintcs(warningindex);
	  print(638L);
	  helpptr = 6;
	  helpline[5] = 639;
	  helpline[4] = 640;
	  helpline[3] = 641;
	  helpline[2] = 642;
	  helpline[1] = 643;
	  helpline[0] = 644;
	  alignstate++;
	  longstate = 111;
	  curtok = partoken;
	  inserror();
	  goto _L22;
	}
	/*:399*/
	unbalance = 1;
	while (true) {
	  q = avail;
	  if (q == 0)
	    q = getavail();
	  else {
	    avail = mem[q - memmin].hh.rh;
	    mem[q - memmin].hh.rh = 0;
	    /*dynused:=dynused+1;*/
	  }
	  mem[p - memmin].hh.rh = q;
	  mem[q - memmin].hh.UU.lh = curtok;
	  p = q;
	  gettoken();
	  if (curtok == partoken) {
	    if (longstate != 112) {   /*396:*/
	      if (longstate == 111) {
		runaway();
		printnl(262);
		print(645L);
		sprintcs(warningindex);
		print(646L);
		helpptr = 3;
		helpline[2] = 647;
		helpline[1] = 648;
		helpline[0] = 649;
		backerror();
	      }
	      pstack[n] = mem[29997 - memmin].hh.rh;
	      alignstate -= unbalance;
	      for (m = 0; m <= n; m++)
		flushlist(pstack[m]);
	      goto _L10;
	    }  /*:396*/
	  }
	  if (curtok >= 768)
	    continue;
	  if (curtok < 512)
	    unbalance++;
	  else {
	    unbalance--;
	    if (unbalance == 0)
	      goto _L31;
	  }
	}
_L31:
	rbraceptr = p;
	q = getavail();
	mem[p - memmin].hh.rh = q;
	mem[q - memmin].hh.UU.lh = curtok;
	p = q;
      } else {
	/*395:*/
	/*:395*/
	if (curtok == 2592) {
	  if (mem[r - memmin].hh.UU.lh <= 3584) {
	    if (mem[r - memmin].hh.UU.lh >= 3328)
	      goto _L22;
	  }
	}
	q = getavail();
	mem[p - memmin].hh.rh = q;
	mem[q - memmin].hh.UU.lh = curtok;
	p = q;
      }
      /*393:*/
      /*:393*/
      m++;
      if (mem[r - memmin].hh.UU.lh > 3584)
	goto _L22;
      if (mem[r - memmin].hh.UU.lh < 3328)
	goto _L22;
_L40:
      if (s != 0) {   /*400:*/
	if (m == 1 && mem[p - memmin].hh.UU.lh < 768) {
	  mem[rbraceptr - memmin].hh.rh = 0;
	  mem[p - memmin].hh.rh = avail;
	  avail = p;
	  /*dynused:=dynused-1;*/
	  p = mem[29997 - memmin].hh.rh;
	  pstack[n] = mem[p - memmin].hh.rh;
	  mem[p - memmin].hh.rh = avail;
	  avail = p;   /*dynused:=dynused-1;*/
	} else
	  pstack[n] = mem[29997 - memmin].hh.rh;
	n++;
	if (eqtb[5292].int_ > 0) {
	  begindiagnostic();
	  printnl(matchchr);
	  printint((long)n);
	  print(656L);
	  showtokenlist((long)pstack[n-1], 0L, 1000L);
	  enddiagnostic(false);
	}
      }
      /*:400*/
      /*:392*/
    } while (mem[r - memmin].hh.UU.lh != 3584);
  }  /*:391*/
  /*390:*/
  while (curinput.statefield == 0 && curinput.locfield == 0 &&
	 curinput.indexfield != 2)
    endtokenlist();
  begintokenlist(refcount, 5);
  curinput.namefield = warningindex;
  curinput.locfield = mem[r - memmin].hh.rh;
  if (n > 0) {   /*:390*/
    if (paramptr + n > maxparamstack) {
      maxparamstack = paramptr + n;
      if (maxparamstack > paramsize)
	overflow(636, (long)paramsize);
    }
    for (m = 0; m <= n - 1; m++)
      paramstack[paramptr + m] = pstack[m];
    paramptr += n;
  }
_L10:
  scannerstatus = savescannerstatus;
  warningindex = savewarningindex;

  /*398:*/
}


/*:389*/
/*379:*/
Static Void insertrelax()
{
  curtok = curcs + 4095;
  backinput();
  curtok = 6716;
  backinput();
  curinput.indexfield = 4;
}


/*:379*/
Static Void passtext PV();

Static Void startinput PV();

Static Void conditional PV();

Static Void getxtoken PV();

Static Void convtoks PV();

Static Void insthetoks PV();


Static Void expand()
{
  halfword t, p, q, r;
  short j;
  long cvbackup;
  smallnumber cvlbackup, radixbackup, cobackup;
  halfword backupbackup;
  smallnumber savescannerstatus;

  cvbackup = curval;
  cvlbackup = curvallevel;
  radixbackup = radix;
  cobackup = curorder;
  backupbackup = mem[29987 - memmin].hh.rh;
  if (curcmd < 111) {   /*367:*/
    if (eqtb[5298].int_ > 1)
      showcurcmdchr();
    switch (curcmd) {

    case 110:   /*386:*/
      if (curmark[curchr] != 0)
	begintokenlist(curmark[curchr], 14);
      break;
      /*:386*/

    case 102:   /*368:*/
      gettoken();
      t = curtok;
      gettoken();
      if (curcmd > 100)
	expand();
      else
	backinput();
      curtok = t;
      backinput();
      break;
      /*:368*/

    case 103:   /*369:*/
      savescannerstatus = scannerstatus;
      scannerstatus = 0;
      gettoken();
      scannerstatus = savescannerstatus;
      t = curtok;
      backinput();
      if (t >= 4095) {
	p = getavail();
	mem[p - memmin].hh.UU.lh = 6718;
	mem[p - memmin].hh.rh = curinput.locfield;
	curinput.startfield = p;
	curinput.locfield = p;
      }
      break;
      /*:369*/

    case 107:   /*372:*/
      r = getavail();
      p = r;
      do {
	getxtoken();
	if (curcs == 0) {
	  q = getavail();
	  mem[p - memmin].hh.rh = q;
	  mem[q - memmin].hh.UU.lh = curtok;
	  p = q;
	}
      } while (curcs == 0);
      if (curcmd != 67) {   /*373:*/
	printnl(262);
	print(625L);
	printesc(505);
	print(626L);
	helpptr = 2;
	helpline[1] = 627;
	helpline[0] = 628;
	backerror();
      }  /*:373*/
      /*374:*/
      j = first;
      p = mem[r - memmin].hh.rh;
      while (p != 0) {
	if (j >= maxbufstack) {
	  maxbufstack = j + 1;
	  if (maxbufstack == bufsize)
	    overflow(256, (long)bufsize);
	}
	buffer[j] = mem[p - memmin].hh.UU.lh & 255;
	j++;
	p = mem[p - memmin].hh.rh;
      }
      if (j > first + 1) {
	nonewcontrolsequence = false;
	curcs = idlookup((long)first, (long)(j - first));
	nonewcontrolsequence = true;
      } else if (j == first)
	curcs = 513;
      else
	curcs = buffer[first] + 257;   /*:374*/
      flushlist(r);
      if (eqtb[curcs-1].hh.UU.U2.b0 == 101)
	eqdefine(curcs, 0, 256);
      curtok = curcs + 4095;
      backinput();
      break;
      /*:372*/

    case 108:
      convtoks();
      break;

    case 109:
      insthetoks();
      break;

    case 105:
      conditional();
      break;

    case 106:   /*510:*/
      if (curchr > iflimit) {
	if (iflimit == 1)
	  insertrelax();
	else {
	  printnl(262);
	  print(777L);
	  printcmdchr(106, curchr);
	  helpptr = 1;
	  helpline[0] = 778;
	  error();
	}
      } else {
	while (curchr != 2)   /*496:*/
	  passtext();
	p = condptr;
	ifline = mem[p - memmin + 1].int_;
	curif = mem[p - memmin].hh.UU.U2.b1;
	iflimit = mem[p - memmin].hh.UU.U2.b0;
	condptr = mem[p - memmin].hh.rh;
	freenode(p, 2);   /*:496*/
      }
      break;

    /*:510*/
    case 104:   /*378:*/
      if (curchr > 0)
	forceeof = true;
      else if (nameinprogress)
	insertrelax();
      else {
	startinput();
	/*:378*/
      }
      break;
      /*370:*/

    default:
      printnl(262);
      print(619L);
      helpptr = 5;
      helpline[4] = 620;
      helpline[3] = 621;
      helpline[2] = 622;
      helpline[1] = 623;
      helpline[0] = 624;
      error();   /*:370*/
      break;
    }
  }
  /*:367*/
  else if (curcmd < 115)
    macrocall();
  else {
    curtok = 6715;
    backinput();
    /*375:*/
    /*:375*/
  }
  curval = cvbackup;
  curvallevel = cvlbackup;
  radix = radixbackup;
  curorder = cobackup;
  mem[29987 - memmin].hh.rh = backupbackup;
}


/*:366*/
/*380:*/
Static Void getxtoken()
{
_L20:
  getnext();
  if (curcmd <= 100)
    goto _L30;
  if (curcmd >= 111) {
    if (curcmd >= 115) {
      curcs = 2620;
      curcmd = 9;
      goto _L30;
    }
    macrocall();
  } else
    expand();
  goto _L20;
_L30:
  if (curcs == 0)
    curtok = curcmd * 256 + curchr;
  else
    curtok = curcs + 4095;
}


/*:380*/
/*381:*/
Static Void xtoken()
{
  while (curcmd > 100) {
    expand();
    getnext();
  }
  if (curcs == 0)
    curtok = curcmd * 256 + curchr;
  else
    curtok = curcs + 4095;
}


/*:381*/
/*403:*/
Static Void scanleftbrace()
{
  /*404:*/
  do {
    getxtoken();   /*:404*/
  } while (curcmd == 10 || curcmd == 0);
  if (curcmd == 1)
    return;
  printnl(262);
  print(657L);
  helpptr = 4;
  helpline[3] = 658;
  helpline[2] = 659;
  helpline[1] = 660;
  helpline[0] = 661;
  backerror();
  curtok = 379;
  curcmd = 1;
  curchr = 123;
  alignstate++;
}


/*:403*/
/*405:*/
Static Void scanoptionalequals()
{
  /*406:*/
  do {
    getxtoken();   /*:406*/
  } while (curcmd == 10);
  if (curtok != 3133)
    backinput();
}


/*:405*/
/*407:*/
Static boolean scankeyword(s)
strnumber s;
{
  boolean Result;
  halfword p = 29987;
  halfword q;
  poolpointer k;

  mem[p - memmin].hh.rh = 0;
  k = strstart[s];
  while (k < strstart[s+1]) {
    getxtoken();
    if (curcs == 0 && (curchr == strpool[k] || curchr == strpool[k] - 32)) {
      q = getavail();
      mem[p - memmin].hh.rh = q;
      mem[q - memmin].hh.UU.lh = curtok;
      p = q;
      k++;
      continue;
    } else {
      if (curcmd == 10 && p == 29987)
	continue;
      backinput();
      if (p != 29987)
	begintokenlist(mem[29987 - memmin].hh.rh, 3);
      Result = false;
      goto _L10;
    }
  }
  flushlist(mem[29987 - memmin].hh.rh);
  Result = true;
_L10:
  return Result;
}


/*:407*/
/*408:*/
Static Void muerror()
{
  printnl(262);
  print(662L);
  helpptr = 1;
  helpline[0] = 663;
  error();
}


/*:408*/
/*409:*/
Static Void scanint PV();


/*433:*/
Static Void scaneightbitint()
{
  scanint();
  if ((unsigned long)curval <= 255)
    return;
  printnl(262);
  print(687L);
  helpptr = 2;
  helpline[1] = 688;
  helpline[0] = 689;
  interror(curval);
  curval = 0;
}


/*:433*/
/*434:*/
Static Void scancharnum()
{
  scanint();
  if ((unsigned long)curval <= 255)
    return;
  printnl(262);
  print(690L);
  helpptr = 2;
  helpline[1] = 691;
  helpline[0] = 689;
  interror(curval);
  curval = 0;
}


/*:434*/
/*435:*/
Static Void scanfourbitint()
{
  scanint();
  if ((unsigned long)curval <= 15)
    return;
  printnl(262);
  print(692L);
  helpptr = 2;
  helpline[1] = 693;
  helpline[0] = 689;
  interror(curval);
  curval = 0;
}


/*:435*/
/*436:*/
Static Void scanfifteenbitint()
{
  scanint();
  if ((unsigned long)curval <= 32767)
    return;
  printnl(262);
  print(694L);
  helpptr = 2;
  helpline[1] = 695;
  helpline[0] = 689;
  interror(curval);
  curval = 0;
}


/*:436*/
/*437:*/
Static Void scantwentysevenbitint()
{
  scanint();
  if ((unsigned long)curval <= 134217727L)
    return;
  printnl(262);
  print(696L);
  helpptr = 2;
  helpline[1] = 697;
  helpline[0] = 689;
  interror(curval);
  curval = 0;
}


/*:437*/
/*577:*/
Static Void scanfontident()
{   /*406:*/
  internalfontnumber f;
  halfword m;

  do {
    getxtoken();   /*:406*/
  } while (curcmd == 10);
  if (curcmd == 88)
    f = eqtb[3933].hh.rh;
  else if (curcmd == 87)
    f = curchr;
  else if (curcmd == 86) {
    m = curchr;
    scanfourbitint();
    f = eqtb[m + curval - 1].hh.rh;
  } else {
    printnl(262);
    print(817L);
    helpptr = 2;
    helpline[1] = 818;
    helpline[0] = 819;
    backerror();
    f = 0;
  }
  curval = f;
}


/*:577*/
/*578:*/
Static Void findfontdimen(writing)
boolean writing;
{
  internalfontnumber f;
  long n;

  scanint();
  n = curval;
  scanfontident();
  f = curval;
  if (n <= 0)
    curval = fmemptr;
  else {
    if (writing && n <= 4 && n >= 2 && fontglue[f] != 0) {
      deleteglueref(fontglue[f]);
      fontglue[f] = 0;
    }
    if (n > fontparams[f]) {
      if (f < fontptr)
	curval = fmemptr;
      else {
	do {
	  if (fmemptr == fontmemsize)
	    overflow(824, (long)fontmemsize);
	  fontinfo[fmemptr].int_ = 0;
	  fmemptr++;
	  fontparams[f]++;
	} while (n != fontparams[f]);
	curval = fmemptr - 1;
      }
    } else {
      /*580:*/
      /*:580*/
      curval = n + parambase[f];
    }
  }
  /*579:*/
  if (curval != fmemptr)   /*:579*/
    return;
  printnl(262);
  print(802L);
  printesc(hash[f+2110].rh);
  print(820L);
  printint((long)fontparams[f]);
  print(821L);
  helpptr = 2;
  helpline[1] = 822;
  helpline[0] = 823;
  error();
}


/*:578*/
/*:409*/
/*413:*/
Static Void scansomethinginternal(level, negative)
smallnumber level;
boolean negative;
{
  halfword m;
  char p;

  m = curchr;
  switch (curcmd) {

  case 85:   /*414:*/
    scancharnum();
    if (m == 5007) {
      curval = eqtb[curval+5006].hh.rh;
      curvallevel = 0;
    } else if (m < 5007) {
      curval = eqtb[m + curval - 1].hh.rh;
      curvallevel = 0;
    } else {
      curval = eqtb[m + curval - 1].int_;
      curvallevel = 0;
    }
    break;
    /*:414*/

  case 71:
  case 72:
  case 86:
  case 87:
  case 88:   /*415:*/
    if (level != 5) {
      printnl(262);
      print(664L);
      helpptr = 3;
      helpline[2] = 665;
      helpline[1] = 666;
      helpline[0] = 667;
      backerror();
      curval = 0;
      curvallevel = 1;
    } else if (curcmd <= 72) {
      if (curcmd < 72) {
	scaneightbitint();
	m = curval + 3422;
      }
      curval = eqtb[m-1].hh.rh;
      curvallevel = 5;
    } else {
      backinput();
      scanfontident();
      curval += 2624;
      curvallevel = 4;
      /*:415*/
    }
    break;

  case 73:
    curval = eqtb[m-1].int_;
    curvallevel = 0;
    break;

  case 74:
    curval = eqtb[m-1].int_;
    curvallevel = 1;
    break;

  case 75:
    curval = eqtb[m-1].hh.rh;
    curvallevel = 2;
    break;

  case 76:
    curval = eqtb[m-1].hh.rh;
    curvallevel = 3;
    break;

  case 79:   /*418:*/
    if (abs(curlist.modefield) != m) {
      printnl(262);
      print(680L);
      printcmdchr(79, m);
      helpptr = 4;
      helpline[3] = 681;
      helpline[2] = 682;
      helpline[1] = 683;
      helpline[0] = 684;
      error();
      if (level != 5) {
	curval = 0;
	curvallevel = 1;
      } else {
	curval = 0;
	curvallevel = 0;
      }
    } else if (m == 1) {
      curval = curlist.auxfield.int_;
      curvallevel = 1;
    } else {
      curval = curlist.auxfield.hh.UU.lh;
      curvallevel = 0;
      /*:418*/
    }
    break;

  case 80:   /*422:*/
    if (curlist.modefield == 0) {
      curval = 0;
      curvallevel = 0;
    } else {
      nest[nestptr] = curlist;
      p = nestptr;
      while (abs(nest[p].modefield) != 1)
	p--;
      curval = nest[p].pgfield;
      curvallevel = 0;
    }
    break;

  /*:422*/
  case 82:   /*419:*/
    if (m == 0)
      curval = deadcycles;
    else
      curval = insertpenalties;
    curvallevel = 0;
    break;
    /*:419*/

  case 81:   /*421:*/
    if (pagecontents == 0 && !outputactive) {
      if (m == 0)
	curval = 1073741823L;
      else
	curval = 0;
    } else
      curval = pagesofar[m];
    curvallevel = 1;
    break;
    /*:421*/

  case 84:   /*423:*/
    if (eqtb[3411].hh.rh == 0)
      curval = 0;
    else
      curval = mem[eqtb[3411].hh.rh - memmin].hh.UU.lh;
    curvallevel = 0;
    break;
    /*:423*/

  case 83:   /*420:*/
    scaneightbitint();
    if (eqtb[curval+3677].hh.rh == 0)
      curval = 0;
    else
      curval = mem[eqtb[curval+3677].hh.rh + m - memmin].int_;
    curvallevel = 1;
    break;
    /*:420*/

  case 68:
  case 69:
    curval = curchr;
    curvallevel = 0;
    break;

  case 77:   /*425:*/
    findfontdimen(false);
    fontinfo[fmemptr].int_ = 0;
    curval = fontinfo[curval].int_;
    curvallevel = 1;
    break;
    /*:425*/

  case 78:   /*426:*/
    scanfontident();
    if (m == 0) {
      curval = hyphenchar[curval];
      curvallevel = 0;
    } else {
      curval = skewchar[curval];
      curvallevel = 0;
    }
    break;
    /*:426*/

  case 89:   /*427:*/
    scaneightbitint();
    switch (m) {

    case 0:
      curval = eqtb[curval+5317].int_;
      break;

    case 1:
      curval = eqtb[curval+5850].int_;
      break;

    case 2:
      curval = eqtb[curval+2899].hh.rh;
      break;

    case 3:
      curval = eqtb[curval+3155].hh.rh;
      break;
    }
    curvallevel = m;
    break;
    /*:427*/

  case 70:   /*424:*/
    if (curchr > 2) {
      if (curchr == 3)
	curval = line;
      else
	curval = lastbadness;
      curvallevel = 0;
    } else {
      if (curchr == 2)
	curval = 0;
      else
	curval = 0;
      curvallevel = curchr;
      if (curlist.tailfield < himemmin && curlist.modefield != 0) {
	switch (curchr) {

	case 0:
	  if (mem[curlist.tailfield - memmin].hh.UU.U2.b0 == 12)
	    curval = mem[curlist.tailfield - memmin + 1].int_;
	  break;

	case 1:
	  if (mem[curlist.tailfield - memmin].hh.UU.U2.b0 == 11)
	    curval = mem[curlist.tailfield - memmin + 1].int_;
	  break;

	case 2:
	  if (mem[curlist.tailfield - memmin].hh.UU.U2.b0 == 10) {
	    curval = mem[curlist.tailfield - memmin + 1].hh.UU.lh;
	    if (mem[curlist.tailfield - memmin].hh.UU.U2.b1 == 99)
	      curvallevel = 3;
	  }
	  break;
	}
      } else if (curlist.modefield == 1 &&
		 curlist.tailfield == curlist.headfield) {
	switch (curchr) {

	case 0:
	  curval = lastpenalty;
	  break;

	case 1:
	  curval = lastkern;
	  break;

	case 2:
	  if (lastglue != 65535L) {
	    curval = lastglue;
	    /*:424*/
	  }
	  break;
	}
      }
    }
    break;
    /*428:*/

  default:
    printnl(262);
    print(685L);
    printcmdchr(curcmd, curchr);
    print(686L);
    printesc(537);
    helpptr = 1;
    helpline[0] = 684;
    error();
    if (level != 5) {
      curval = 0;
      curvallevel = 1;
    } else {
      curval = 0;
      curvallevel = 0;
    }
    break;
  }
  /*:428*/
  while (curvallevel > level) {   /*429:*/
    if (curvallevel == 2)
      curval = mem[curval - memmin + 1].int_;
    else if (curvallevel == 3)
      muerror();
    curvallevel--;
  }  /*:429*/
  /*430:*/
  if (!negative) {
    if (curvallevel >= 2 && curvallevel <= 3)
      mem[curval - memmin].hh.rh++;   /*:430*/
    return;
  }
  if (curvallevel < 2) {
    curval = -curval;
    return;
  }
  curval = newspec((int)curval);   /*431:*/
  mem[curval - memmin + 1].int_ = -mem[curval - memmin + 1].int_;
  mem[curval - memmin + 2].int_ = -mem[curval - memmin + 2].int_;
  mem[curval - memmin + 3].int_ = -mem[curval - memmin + 3].int_;   /*:431*/
}


/*:413*/
/*440:*/
Static Void scanint()
{
  boolean negative = false;
  long m;
  smallnumber d;
  boolean vacuous;
  boolean OKsofar = true;

  radix = 0;
  /*441:*/
  do {   /*406:*/
    do {
      getxtoken();   /*:406*/
    } while (curcmd == 10);
    if (curtok == 3117) {   /*:441*/
      negative = !negative;
      curtok = 3115;
    }
  } while (curtok == 3115);
  if (curtok == 3168) {   /*442:*/
    gettoken();
    if (curtok < 4095) {
      curval = curchr;
      if (curcmd <= 2) {
	if (curcmd == 2)
	  alignstate++;
	else
	  alignstate--;
      }
    } else if (curtok < 4352)
      curval = curtok - 4096;
    else
      curval = curtok - 4352;
    if (curval > 255) {
      printnl(262);
      print(698L);
      helpptr = 2;
      helpline[1] = 699;
      helpline[0] = 700;
      curval = 48;
      backerror();
    } else {
      getxtoken();
      if (curcmd != 10)
	backinput();
    }
  }
  /*:442*/
  else if (curcmd >= 68 && curcmd <= 89) {
    /*443:*/
    /*:443*/
    scansomethinginternal(0, false);
  } else {
    radix = 10;
    m = 214748364L;
    if (curtok == 3111) {
      radix = 8;
      m = 268435456L;
      getxtoken();
    } else if (curtok == 3106) {
      radix = 16;
      m = 134217728L;
      getxtoken();
    }
    vacuous = true;
    curval = 0;
    /*445:*/
    while (true) {
      if (curtok < radix + 3120 && curtok >= 3120 && curtok <= 3129)
	d = curtok - 3120;
      else if (radix == 16) {
	if (curtok <= 2886 && curtok >= 2881)
	  d = curtok - 2871;
	else if (curtok <= 3142 && curtok >= 3137)
	  d = curtok - 3127;
	else
	  goto _L30;
      } else
	goto _L30;
      vacuous = false;
      if (curval >= m && (curval > m || d > 7 || radix != 10)) {
	if (OKsofar) {
	  printnl(262);
	  print(701L);
	  helpptr = 2;
	  helpline[1] = 702;
	  helpline[0] = 703;
	  error();
	  curval = 2147483647L;
	  OKsofar = false;
	}
      } else
	curval = curval * radix + d;
      getxtoken();
    }
_L30:   /*:445*/
    if (vacuous) {   /*446:*/
      printnl(262);
      print(664L);
      helpptr = 3;
      helpline[2] = 665;
      helpline[1] = 666;
      helpline[0] = 667;
      backerror();
    }
    /*:446*/
    else if (curcmd != 10)
      backinput();
  }
  /*444:*/
  /*:444*/
  if (negative)
    curval = -curval;
}


/*:440*/
/*448:*/
Static Void scandimen(mu, inf, shortcut)
boolean mu, inf, shortcut;
{   /*:450*/
  boolean negative = false;
  long f = 0;
  /*450:*/
  long num, denom;
  smallnumber k, kk;
  halfword p, q;
  scaled v;
  long savecurval;

  aritherror = false;
  curorder = 0;
  if (!shortcut) {   /*441:*/
    do {   /*406:*/
      do {
	getxtoken();   /*:406*/
      } while (curcmd == 10);
      if (curtok == 3117) {   /*:441*/
	negative = !negative;
	curtok = 3115;
      }
    } while (curtok == 3115);
    if (curcmd >= 68 && curcmd <= 89) {   /*449:*/
      if (mu) {
	scansomethinginternal(3, false);
	/*451:*/
	if (curvallevel >= 2) {   /*:451*/
	  v = mem[curval - memmin + 1].int_;
	  deleteglueref((int)curval);
	  curval = v;
	}
	if (curvallevel == 3)
	  goto _L89;
	if (curvallevel != 0)
	  muerror();
      } else {
	scansomethinginternal(1, false);
	if (curvallevel == 1)
	  goto _L89;
      }
    } else {
      /*:449*/
      backinput();
      if (curtok == 3116)
	curtok = 3118;
      if (curtok != 3118)
	scanint();
      else {
	radix = 10;
	curval = 0;
      }
      if (curtok == 3116)
	curtok = 3118;
      if (radix == 10 && curtok == 3118) {   /*452:*/
	k = 0;
	p = 0;
	gettoken();
	while (true) {
	  getxtoken();
	  if (curtok > 3129 || curtok < 3120)
	    goto _L31;
	  if (k >= 17)
	    continue;
	  q = getavail();
	  mem[q - memmin].hh.rh = p;
	  mem[q - memmin].hh.UU.lh = curtok - 3120;
	  p = q;
	  k++;
	}
_L31:
	for (kk = k - 1; kk >= 0; kk--) {
	  dig[kk] = mem[p - memmin].hh.UU.lh;
	  q = p;
	  p = mem[p - memmin].hh.rh;
	  mem[q - memmin].hh.rh = avail;
	  avail = q;   /*dynused:=dynused-1;*/
	}
	f = rounddecimals(k);
	if (curcmd != 10)
	  backinput();
      }
      /*:452*/
    }
  }
  if (curval < 0) {
    negative = !negative;
    curval = -curval;
  }
  /*453:*/
  if (inf) {
    /*454:*/
    if (scankeyword(311)) {
      curorder = 1;
      while (scankeyword(108)) {
	if (curorder != 3) {
	  curorder++;
	  continue;
	}
	printnl(262);
	print(705L);
	print(706L);
	helpptr = 1;
	helpline[0] = 707;
	error();
      }
      goto _L88;
    }  /*:454*/
  }
  /*455:*/
  savecurval = curval;
  /*406:*/
  do {
    getxtoken();
    /*:406*/
  } while (curcmd == 10);
  if (curcmd >= 68 && curcmd <= 89) {
    if (mu) {
      scansomethinginternal(3, false);
      /*451:*/
      if (curvallevel >= 2) {
	v = mem[curval - memmin + 1].int_;
	deleteglueref((int)curval);
	curval = v;
      }  /*:451*/
      if (curvallevel != 3)
	muerror();
    } else
      scansomethinginternal(1, false);
    v = curval;
    goto _L40;
  }
  backinput();
  if (mu)
    goto _L45;
  if (scankeyword(708))
    v = fontinfo[parambase[eqtb[3933].hh.rh] + 6].int_;   /*558:*/
    /*:558*/
  else if (scankeyword(709))
    v = fontinfo[parambase[eqtb[3933].hh.rh] + 5].int_;   /*559:*/
    /*:559*/
  else
    goto _L45;
  /*443:*/
  getxtoken();
  if (curcmd != 10)   /*:443*/
    backinput();
_L40:
  curval = multandadd(savecurval, v, xnoverd(v, f, 65536L), 1073741823L);
  goto _L89;
_L45:   /*:455*/
  if (mu) {   /*456:*/
    if (scankeyword(337))
      goto _L88;
    else {
      printnl(262);
      print(705L);
      print(710L);
      helpptr = 4;
      helpline[3] = 711;
      helpline[2] = 712;
      helpline[1] = 713;
      helpline[0] = 714;
      error();
      goto _L88;
    }
  }
  /*:456*/
  if (scankeyword(704)) {   /*457:*/
    preparemag();
    if (eqtb[5279].int_ != 1000) {
      curval = xnoverd(curval, 1000L, eqtb[5279].int_);
      f = (f * 1000 + tex_remainder * 65536L) / eqtb[5279].int_;
      curval += f / 65536L;
      f %= 65536L;
    }
  }  /*:457*/
  if (scankeyword(397))
    goto _L88;
  /*458:*/
  if (scankeyword(715)) {
    num = 7227;
    denom = 100;
  } else if (scankeyword(716)) {
    num = 12;
    denom = 1;
  } else if (scankeyword(717)) {
    num = 7227;
    denom = 254;
  } else if (scankeyword(718)) {
    num = 7227;
    denom = 2540;
  } else if (scankeyword(719)) {
    num = 7227;
    denom = 7200;
  } else if (scankeyword(720)) {
    num = 1238;
    denom = 1157;
  } else if (scankeyword(721)) {
    num = 14856;
    denom = 1157;
  } else if (scankeyword(722))
    goto _L30;
  else {
    printnl(262);
    print(705L);
    print(723L);
    helpptr = 6;
    helpline[5] = 724;
    helpline[4] = 725;
    helpline[3] = 726;
    helpline[2] = 712;
    helpline[1] = 713;
    helpline[0] = 714;
    error();
    goto _L32;
    /*459:*/
    /*:459*/
  }
  curval = xnoverd(curval, num, denom);
  f = (num * f + tex_remainder * 65536L) / denom;
  curval += f / 65536L;
  f %= 65536L;
_L32:   /*:458*/
_L88:
  if (curval >= 16384)
    aritherror = true;
  else
    curval = curval * 65536L + f;
_L30:   /*:453*/
  /*443:*/
  getxtoken();
  if (curcmd != 10)   /*:443*/
    backinput();
_L89:
  if (aritherror || labs(curval) >= 1073741824L) {   /*460:*/
    printnl(262);
    print(727L);
    helpptr = 2;
    helpline[1] = 728;
    helpline[0] = 729;
    error();
    curval = 1073741823L;
    aritherror = false;
  }
  /*:460*/
  if (negative)
    curval = -curval;
}


/*:448*/
/*461:*/
Static Void scanglue(level)
smallnumber level;
{
  boolean negative = false;
  halfword q;
  boolean mu;

  mu = (level == 3);
  /*441:*/
  do {
    /*406:*/
    do {
      getxtoken();   /*:406*/
    } while (curcmd == 10);
    if (curtok == 3117) {   /*:441*/
      negative = !negative;
      curtok = 3115;
    }
  } while (curtok == 3115);
  if (curcmd >= 68 && curcmd <= 89) {
    scansomethinginternal(level, negative);
    if (curvallevel >= 2) {
      if (curvallevel != level)
	muerror();
      goto _L10;
    }
    if (curvallevel == 0)
      scandimen(mu, false, true);
    else if (level == 3)
      muerror();
  } else {
    backinput();
    scandimen(mu, false, false);
    if (negative)
      curval = -curval;
  }
  /*462:*/
  q = newspec(0);
  mem[q - memmin + 1].int_ = curval;
  if (scankeyword(730)) {
    scandimen(mu, true, false);
    mem[q - memmin + 2].int_ = curval;
    mem[q - memmin].hh.UU.U2.b0 = curorder;
  }
  if (scankeyword(731)) {
    scandimen(mu, true, false);
    mem[q - memmin + 3].int_ = curval;
    mem[q - memmin].hh.UU.U2.b1 = curorder;
  }
  curval = q;   /*:462*/
_L10: ;
}


/*:461*/
/*463:*/
Static halfword scanrulespec()
{
  halfword q;

  q = newrule();
  if (curcmd == 35)
    mem[q - memmin + 1].int_ = 26214;
  else {
    mem[q - memmin + 3].int_ = 26214;
    mem[q - memmin + 2].int_ = 0;
  }
_L21:
  if (scankeyword(732)) {
    scandimen(false, false, false);
    mem[q - memmin + 1].int_ = curval;
    goto _L21;
  }
  if (scankeyword(733)) {
    scandimen(false, false, false);
    mem[q - memmin + 3].int_ = curval;
    goto _L21;
  }
  if (!scankeyword(734))
    return q;
  scandimen(false, false, false);
  mem[q - memmin + 2].int_ = curval;
  goto _L21;
/* p2c: tex.p: Note: Deleting unreachable code [255] */
}


/*:463*/
/*464:*/
Static halfword strtoks(b)
poolpointer b;
{
  halfword p = 29997;
  halfword q, t;
  poolpointer k;

  if (poolptr + 1 > poolsize)
    overflow(257, (long)(poolsize - initpoolptr));
  mem[p - memmin].hh.rh = 0;
  k = b;
  while (k < poolptr) {
    t = strpool[k];
    if (t == 32)
      t = 2592;
    else
      t += 3072;
    q = avail;
    if (q == 0)
      q = getavail();
    else {
      avail = mem[q - memmin].hh.rh;
      mem[q - memmin].hh.rh = 0;
      /*dynused:=dynused+1;*/
    }
    mem[p - memmin].hh.rh = q;
    mem[q - memmin].hh.UU.lh = t;
    p = q;
    k++;
  }
  poolptr = b;
  return p;
}


/*:464*/
/*465:*/
Static halfword thetoks()
{
  char oldsetting;
  halfword p, q, r;
  poolpointer b;

  getxtoken();
  scansomethinginternal(5, false);
  if (curvallevel >= 4) {   /*466:*/
    p = 29997;
    mem[p - memmin].hh.rh = 0;
    if (curvallevel == 4) {
      q = getavail();
      mem[p - memmin].hh.rh = q;
      mem[q - memmin].hh.UU.lh = curval + 4095;
      p = q;
      return p;
    }
    if (curval == 0)
      return p;
    r = mem[curval - memmin].hh.rh;
    while (r != 0) {
      q = avail;
      if (q == 0)
	q = getavail();
      else {
	avail = mem[q - memmin].hh.rh;
	mem[q - memmin].hh.rh = 0;
	/*dynused:=dynused+1;*/
      }
      mem[p - memmin].hh.rh = q;
      mem[q - memmin].hh.UU.lh = mem[r - memmin].hh.UU.lh;
      p = q;
      r = mem[r - memmin].hh.rh;
    }
    return p;
  }
  /*:466*/
  else {
    oldsetting = selector;
    selector = 21;
    b = poolptr;
    switch (curvallevel) {

    case 0:
      printint(curval);
      break;

    case 1:
      printscaled(curval);
      print(397L);
      break;

    case 2:
      printspec(curval, 397);
      deleteglueref((int)curval);
      break;

    case 3:
      printspec(curval, 337);
      deleteglueref((int)curval);
      break;
    }
    selector = oldsetting;
    return (strtoks(b));
  }
}


/*:465*/
/*467:*/
Static Void insthetoks()
{
  mem[29988 - memmin].hh.rh = thetoks();
  begintokenlist(mem[29997 - memmin].hh.rh, 4);
}


/*:467*/
/*470:*/
Static Void convtoks()
{
  char oldsetting;
  char c;
  smallnumber savescannerstatus;
  poolpointer b;

  c = curchr;   /*471:*/
  switch (c) {   /*:471*/

  case 0:
  case 1:
    scanint();
    break;

  case 2:
  case 3:
    savescannerstatus = scannerstatus;
    scannerstatus = 0;
    gettoken();
    scannerstatus = savescannerstatus;
    break;

  case 4:
    scanfontident();
    break;

  case 5:
    if (jobname == 0)
      openlogfile();
    break;
  }
  oldsetting = selector;
  selector = 21;
  b = poolptr;   /*472:*/
  switch (c) {   /*:472*/

  case 0:
    printint(curval);
    break;

  case 1:
    printromanint(curval);
    break;

  case 2:
    if (curcs != 0)
      sprintcs(curcs);
    else
      printchar(curchr);
    break;

  case 3:
    printmeaning();
    break;

  case 4:
    print((long)fontname[curval]);
    if (fontsize[curval] != fontdsize[curval]) {
      print(741L);
      printscaled(fontsize[curval]);
      print(397L);
    }
    break;

  case 5:
    print((long)jobname);
    break;
  }
  selector = oldsetting;
  mem[29988 - memmin].hh.rh = strtoks(b);
  begintokenlist(mem[29997 - memmin].hh.rh, 4);
}


/*:470*/
/*473:*/
Static halfword scantoks(macrodef, xpand)
boolean macrodef, xpand;
{
  halfword t = 3120;
  halfword s, p, q;
  halfword unbalance = 1, hashbrace = 0;

  if (macrodef)
    scannerstatus = 2;
  else
    scannerstatus = 5;
  warningindex = curcs;
  defref = getavail();
  mem[defref - memmin].hh.UU.lh = 0;
  p = defref;
  if (macrodef) {   /*474:*/
    while (true) {
_L22:
      gettoken();
      if (curtok < 768)
	goto _L31;
      if (curcmd == 6) {   /*476:*/
	s = curchr + 3328;
	gettoken();
	if (curtok < 512) {
	  hashbrace = curtok;
	  q = getavail();
	  mem[p - memmin].hh.rh = q;
	  mem[q - memmin].hh.UU.lh = curtok;
	  p = q;
	  q = getavail();
	  mem[p - memmin].hh.rh = q;
	  mem[q - memmin].hh.UU.lh = 3584;
	  p = q;
	  goto _L30;
	}
	if (t == 3129) {
	  printnl(262);
	  print(744L);
	  helpptr = 2;
	  helpline[1] = 745;
	  helpline[0] = 746;
	  error();
	  goto _L22;
	}
	t++;
	if (curtok != t) {
	  printnl(262);
	  print(747L);
	  helpptr = 2;
	  helpline[1] = 748;
	  helpline[0] = 749;
	  backerror();
	}
	curtok = s;
      }
      /*:476*/
      q = getavail();
      mem[p - memmin].hh.rh = q;
      mem[q - memmin].hh.UU.lh = curtok;
      p = q;
    }
_L31:
    q = getavail();
    mem[p - memmin].hh.rh = q;
    mem[q - memmin].hh.UU.lh = 3584;
    p = q;
    if (curcmd == 2) {   /*475:*/
      printnl(262);
      print(657L);
      alignstate++;
      helpptr = 2;
      helpline[1] = 742;
      helpline[0] = 743;
      error();
      goto _L40;
    }  /*:475*/
_L30: ;
  }
  /*:474*/
  else {
    scanleftbrace();
    /*477:*/
  }
  while (true) {   /*:477*/
    if (xpand) {   /*478:*/
      while (true) {
	getnext();
	if (curcmd <= 100)
	  goto _L32;
	if (curcmd != 109)
	  expand();
	else {
	  q = thetoks();
	  if (mem[29997 - memmin].hh.rh != 0) {
	    mem[p - memmin].hh.rh = mem[29997 - memmin].hh.rh;
	    p = q;
	  }
	}
      }
_L32:
      xtoken();
    }
    /*:478*/
    else
      gettoken();
    if (curtok < 768) {
      if (curcmd < 2)
	unbalance++;
      else {
	unbalance--;
	if (unbalance == 0)
	  goto _L40;
      }
    } else if (curcmd == 6) {
      if (macrodef) {   /*479:*/
	s = curtok;
	if (xpand)
	  getxtoken();
	else
	  gettoken();
	if (curcmd != 6) {
	  if (curtok <= 3120 || curtok > t) {
	    printnl(262);
	    print(750L);
	    sprintcs(warningindex);
	    helpptr = 3;
	    helpline[2] = 751;
	    helpline[1] = 752;
	    helpline[0] = 753;
	    backerror();
	    curtok = s;
	  } else
	    curtok = curchr + 1232;
	}
      }  /*:479*/
    }
    q = getavail();
    mem[p - memmin].hh.rh = q;
    mem[q - memmin].hh.UU.lh = curtok;
    p = q;
  }
_L40:
  scannerstatus = 0;
  if (hashbrace == 0)
    return p;
  q = getavail();
  mem[p - memmin].hh.rh = q;
  mem[q - memmin].hh.UU.lh = hashbrace;
  p = q;
  return p;
}


/*:473*/
/*482:*/
Static Void readtoks(n, r)
long n;
halfword r;
{
  halfword p, q;
  long s;
  smallnumber m;

  scannerstatus = 2;
  warningindex = r;
  defref = getavail();
  mem[defref - memmin].hh.UU.lh = 0;
  p = defref;
  q = getavail();
  mem[p - memmin].hh.rh = q;
  mem[q - memmin].hh.UU.lh = 3584;
  p = q;
  if ((unsigned long)n > 15)
    m = 16;
  else
    m = n;
  s = alignstate;
  alignstate = 1000000L;
  do {   /*483:*/
    beginfilereading();
    curinput.namefield = m + 1;
    if (readopen[m] == 2) {   /*484:*/
      if (interaction > 1) {
	if (n < 0) {
	  print(338L);
	  terminput();
	} else {
	  println();
	  sprintcs(r);
	  print(61L);
	  terminput();
	  n = -1;
	}
      } else
	fatalerror(754);
    } else if (readopen[m] == 1) {   /*485:*/
      /*:484*/
      if (inputln(&readfile[m], false))
	readopen[m] = 0;
      else {
	aclose(&readfile[m]);
	readopen[m] = 2;
      }
    } else {
      /*:485*/
      if (!inputln(&readfile[m], true)) {
	aclose(&readfile[m]);
	readopen[m] = 2;
	if (alignstate != 1000000L) {
	  runaway();
	  printnl(262);
	  print(755L);
	  printesc(534);
	  helpptr = 1;
	  helpline[0] = 756;
	  alignstate = 1000000L;
	  curinput.limitfield = 0;
	  error();
	  /*486:*/
	  /*:486*/
	}
      }
    }
    curinput.limitfield = last;
    if ((unsigned long)eqtb[5310].int_ > 255)
      curinput.limitfield--;
    else
      buffer[curinput.limitfield] = eqtb[5310].int_;
    first = curinput.limitfield + 1;
    curinput.locfield = curinput.startfield;
    curinput.statefield = 33;
    while (true) {
      gettoken();
      if (curtok == 0)
	goto _L30;
      if (alignstate < 1000000L) {
	do {
	  gettoken();
	} while (curtok != 0);
	alignstate = 1000000L;
	goto _L30;
      }
      q = getavail();
      mem[p - memmin].hh.rh = q;
      mem[q - memmin].hh.UU.lh = curtok;
      p = q;
    }
_L30:   /*:483*/
    endfilereading();
  } while (alignstate != 1000000L);
  curval = defref;
  scannerstatus = 0;
  alignstate = s;
}


/*:482*/
/*494:*/
Static Void passtext()
{
  long l = 0;
  smallnumber savescannerstatus;

  savescannerstatus = scannerstatus;
  scannerstatus = 1;
  skipline = line;
  while (true) {
    getnext();
    if (curcmd == 106) {
      if (l == 0)
	goto _L30;
      if (curchr == 2)
	l--;
    } else if (curcmd == 105)
      l++;
  }
_L30:
  scannerstatus = savescannerstatus;
}


/*:494*/
/*497:*/
Static Void changeiflimit(l, p)
smallnumber l;
halfword p;
{
  halfword q;

  if (p == condptr)
    iflimit = l;
  else {
    q = condptr;
    while (true) {
      if (q == 0)
	confusion(757);
      if (mem[q - memmin].hh.rh == p) {
	mem[q - memmin].hh.UU.U2.b0 = l;
	goto _L10;
      }
      q = mem[q - memmin].hh.rh;
    }
  }
_L10: ;
}


/*:497*/
/*498:*/
Static Void conditional()
{   /*495:*/
  boolean b;
  char r;
  long m, n;
  halfword p, q;
  smallnumber savescannerstatus;
  halfword savecondptr;
  smallnumber thisif;

  p = getnode(2L);
  mem[p - memmin].hh.rh = condptr;
  mem[p - memmin].hh.UU.U2.b0 = iflimit;
  mem[p - memmin].hh.UU.U2.b1 = curif;
  mem[p - memmin + 1].int_ = ifline;
  condptr = p;
  curif = curchr;
  iflimit = 1;
  ifline = line;   /*:495*/
  savecondptr = condptr;
  thisif = curchr;
  /*501:*/
  switch (thisif) {   /*:501*/

  case 0:
  case 1:
    /*506:*/
    getxtoken();
    if (curcmd == 0) {
      if (curchr == 257) {
	curcmd = 13;
	curchr = curtok - 4096;
      }
    }
    if (curcmd > 13 || curchr > 255) {
      m = 0;
      n = 256;
    } else {
      m = curcmd;
      n = curchr;
    }
    getxtoken();
    if (curcmd == 0) {
      if (curchr == 257) {
	curcmd = 13;
	curchr = curtok - 4096;
      }
    }
    if (curcmd > 13 || curchr > 255) {
      curcmd = 0;
      curchr = 256;
    }
    if (thisif == 0)
      b = (n == curchr);
    else
      b = (m == curcmd);
    break;
    /*:506*/

  case 2:
  case 3:   /*503:*/
    if (thisif == 2)
      scanint();
    else
      scandimen(false, false, false);
    n = curval;   /*406:*/
    do {
      getxtoken();   /*:406*/
    } while (curcmd == 10);
    if (curtok >= 3132 && curtok <= 3134)
      r = curtok - 3072;
    else {
      printnl(262);
      print(781L);
      printcmdchr(105, thisif);
      helpptr = 1;
      helpline[0] = 782;
      backerror();
      r = 61;
    }
    if (thisif == 2)
      scanint();
    else
      scandimen(false, false, false);
    switch (r) {

    case 60:
      b = (n < curval);
      break;

    case 61:
      b = (n == curval);
      break;

    case 62:
      b = (n > curval);
      break;
    }
    break;
    /*:503*/

  case 4:   /*504:*/
    scanint();
    b = curval & 1;
    break;
    /*:504*/

  case 5:
    b = (abs(curlist.modefield) == 1);
    break;

  case 6:
    b = (abs(curlist.modefield) == 102);
    break;

  case 7:
    b = (abs(curlist.modefield) == 203);
    break;

  case 8:
    b = (curlist.modefield < 0);
    break;

  case 9:
  case 10:
  case 11:   /*505:*/
    scaneightbitint();
    p = eqtb[curval+3677].hh.rh;
    if (thisif == 9)
      b = (p == 0);
    else if (p == 0)
      b = false;
    else if (thisif == 10)
      b = (mem[p - memmin].hh.UU.U2.b0 == 0);
    else
      b = (mem[p - memmin].hh.UU.U2.b0 == 1);
    break;
    /*:505*/

  case 12:   /*507:*/
    savescannerstatus = scannerstatus;
    scannerstatus = 0;
    getnext();
    n = curcs;
    p = curcmd;
    q = curchr;
    getnext();
    if (curcmd != p)
      b = false;
    else if (curcmd < 111)
      b = (curchr == q);
    else {
      /*508:*/
      p = mem[curchr - memmin].hh.rh;
      q = mem[eqtb[n-1].hh.rh - memmin].hh.rh;
      if (p == q)
	b = true;
      else {
	while (p != 0 && q != 0) {
	  if (mem[p - memmin].hh.UU.lh != mem[q - memmin].hh.UU.lh)
	    p = 0;
	  else {
	    p = mem[p - memmin].hh.rh;
	    q = mem[q - memmin].hh.rh;
	  }
	}
	b = (p == 0 && q == 0);
      }
    }
    /*:508*/
    scannerstatus = savescannerstatus;
    break;
    /*:507*/

  case 13:
    scanfourbitint();
    b = (readopen[curval] == 2);
    break;

  case 14:
    b = true;
    break;

  case 15:
    b = false;
    break;

  case 16:   /*509:*/
    scanint();
    n = curval;
    if (eqtb[5298].int_ > 1) {
      begindiagnostic();
      print(783L);
      printint(n);
      printchar(125);
      enddiagnostic(false);
    }
    while (n != 0) {
      passtext();
      if (condptr == savecondptr) {
	if (curchr != 4)
	  goto _L50;
	n--;
	continue;
      }
      if (curchr != 2)   /*496:*/
	continue;
      /*:496*/
      p = condptr;
      ifline = mem[p - memmin + 1].int_;
      curif = mem[p - memmin].hh.UU.U2.b1;
      iflimit = mem[p - memmin].hh.UU.U2.b0;
      condptr = mem[p - memmin].hh.rh;
      freenode(p, 2);
    }
    changeiflimit(4, savecondptr);
    goto _L10;
    break;
    /*:509*/
  }
  if (eqtb[5298].int_ > 1) {   /*502:*/
    begindiagnostic();
    if (b)
      print(779L);
    else
      print(780L);
    enddiagnostic(false);
  }  /*:502*/
  if (b) {
    changeiflimit(3, savecondptr);
    goto _L10;
  }
  /*500:*/
  while (true) {
    passtext();
    if (condptr == savecondptr) {
      if (curchr != 4)
	goto _L50;
      printnl(262);
      print(777L);
      printesc(775);
      helpptr = 1;
      helpline[0] = 778;
      error();
      continue;
    }
    if (curchr != 2)   /*496:*/
      continue;
    /*:496*/
    p = condptr;
    ifline = mem[p - memmin + 1].int_;
    curif = mem[p - memmin].hh.UU.U2.b1;
    iflimit = mem[p - memmin].hh.UU.U2.b0;
    condptr = mem[p - memmin].hh.rh;
    freenode(p, 2);
  }  /*:500*/
_L50:
  if (curchr == 2) {   /*496:*/
    p = condptr;
    ifline = mem[p - memmin + 1].int_;
    curif = mem[p - memmin].hh.UU.U2.b1;
    iflimit = mem[p - memmin].hh.UU.U2.b0;
    condptr = mem[p - memmin].hh.rh;
    freenode(p, 2);
  }
  /*:496*/
  else
    iflimit = 2;
_L10: ;
}


/*:498*/
/*515:*/
Static Void beginname()
{
  areadelimiter = 0;
  extdelimiter = 0;
}


/*:515*/
/*516:*/
Static boolean morename(c)
ASCIIcode c;
{
  if (c == 32)
    return false;
  else {
    if (poolptr + 1 > poolsize)
      overflow(257, (long)(poolsize - initpoolptr));
    strpool[poolptr] = c;
    poolptr++;
    if (c == 62 || c == 58) {
      areadelimiter = poolptr - strstart[strptr];
      extdelimiter = 0;
    } else if (c == 46 && extdelimiter == 0)
      extdelimiter = poolptr - strstart[strptr];
    return true;
  }
}


/*:516*/
/*517:*/
Static Void endname()
{
  if (strptr + 3 > maxstrings)
    overflow(258, (long)(maxstrings - initstrptr));
  if (areadelimiter == 0)
    curarea = 338;
  else {
    curarea = strptr;
    strstart[strptr+1] = strstart[strptr] + areadelimiter;
    strptr++;
  }
  if (extdelimiter == 0) {
    curext = 338;
    curname = makestring();
    return;
  }
  curname = strptr;
  strstart[strptr+1] = strstart[strptr] + extdelimiter - areadelimiter - 1;
  strptr++;
  curext = makestring();
}


/*:517*/
/*519:*/
Static Void packfilename(n, a, e)
strnumber n, a, e;
{
  long k = 0;
  ASCIIcode c;
  poolpointer j, FORLIM;

  FORLIM = strstart[a+1];
  for (j = strstart[a]; j <= FORLIM - 1; j++) {
    c = strpool[j];
    k++;
    if (k <= filenamesize)
      nameoffile[k-1] = xchr[c];
  }
  FORLIM = strstart[n+1];
  for (j = strstart[n]; j <= FORLIM - 1; j++) {
    c = strpool[j];
    k++;
    if (k <= filenamesize)
      nameoffile[k-1] = xchr[c];
  }
  FORLIM = strstart[e+1];
  for (j = strstart[e]; j <= FORLIM - 1; j++) {
    c = strpool[j];
    k++;
    if (k <= filenamesize)
      nameoffile[k-1] = xchr[c];
  }
  if (k <= filenamesize)
    namelength = k;
  else
    namelength = filenamesize;
  for (k = namelength; k < filenamesize; k++)
    nameoffile[k] = ' ';
}


/*:519*/
/*523:*/
Static Void packbufferedname(n, a, b)
smallnumber n;
long a, b;
{
  long k = 0;
  ASCIIcode c;
  long j;

  if (n + b - a + 5 > filenamesize)
    b = a + filenamesize - n - 5;
  for (j = 0; j < n; j++) {
    c = xord[TEXformatdefault[j]];
    k++;
    if (k <= filenamesize)
      nameoffile[k-1] = xchr[c];
  }
  for (j = a; j <= b; j++) {
    c = buffer[j];
    k++;
    if (k <= filenamesize)
      nameoffile[k-1] = xchr[c];
  }
  for (j = 16; j <= 19; j++) {
    c = xord[TEXformatdefault[j]];
    k++;
    if (k <= filenamesize)
      nameoffile[k-1] = xchr[c];
  }
  if (k <= filenamesize)
    namelength = k;
  else
    namelength = filenamesize;
  for (k = namelength; k < filenamesize; k++)
    nameoffile[k] = ' ';
}


/*:523*/
/*525:*/
Static strnumber makenamestring()
{
  char k, FORLIM;

  if (poolptr + namelength > poolsize || strptr == maxstrings ||
      poolptr - strstart[strptr] > 0)
    return 63;
  else {
    FORLIM = namelength;
    for (k = 0; k <= FORLIM - 1; k++) {
      strpool[poolptr] = xord[nameoffile[k]];
      poolptr++;
    }
    return (makestring());
  }
}


Static strnumber amakenamestring(f)
alphafile *f;
{
  return (makenamestring());
}


Static strnumber bmakenamestring(f)
bytefile *f;
{
  return (makenamestring());
}


Static strnumber wmakenamestring(f)
wordfile *f;
{
  return (makenamestring());
}


/*:525*/
/*526:*/
Static Void scanfilename()
{
  nameinprogress = true;
  beginname();   /*406:*/
  do {
    getxtoken();   /*:406*/
  } while (curcmd == 10);
  while (true) {
    if (curcmd > 12 || curchr > 255) {
      backinput();
      goto _L30;
    }
    if (!morename(curchr))
      goto _L30;
    getxtoken();
  }
_L30:
  endname();
  nameinprogress = false;
}


/*:526*/
/*529:*/
Static Void packjobname(s)
strnumber s;
{
  curarea = 338;
  curext = s;
  curname = jobname;
  packfilename(curname, curarea, curext);
}


/*:529*/
/*530:*/
Static Void promptfilename(s, e)
strnumber s, e;
{
  short k;

  if (s == 787) {
    printnl(262);
    print(788L);
  } else {
    printnl(262);
    print(789L);
  }
  printfilename((long)curname, (long)curarea, (long)curext);
  print(790L);
  if (e == 791)
    showcontext();
  printnl(792);
  print((long)s);
  if (interaction < 2)
    fatalerror(793);
  breakin(termin, true);
/* p2c: tex.p, line 2188: Warning: Symbol 'BREAKIN' is not defined [221] */
  print(568L);
  terminput();   /*531:*/
  beginname();
  k = first;
  while (buffer[k] == 32 && k < last)
    k++;
  while (true) {
    if (k == last)
      goto _L30;
    if (!morename(buffer[k]))
      goto _L30;
    k++;
  }
_L30:
  endname();   /*:531*/
  if (curext == 338)
    curext = e;
  packfilename(curname, curarea, curext);
}


/*:530*/
/*534:*/
Static Void openlogfile()
{
  char oldsetting;
  short k;
  short l;
  Char months[36];
  Char TEMP = 'T';
  short FORLIM;

  oldsetting = selector;
  if (jobname == 0)
    jobname = 796;
  packjobname(797);
  while (!aopenout(&logfile)) {   /*535:*/
    selector = 17;
    promptfilename(799, 797);
  }
  /*:535*/
  logname = amakenamestring(&logfile);
  selector = 18;
  logopened = true;
  /*536:*/
/* p2c: tex.p, line 2200:
 * Warning: Char constant with more than one character [154] */
  fwrite(&TEMP, 1, 1, logfile.f);
  slowprint((long)formatident);
  print(800L);
  printint(sysday);
  printchar(32);
  memcpy(months, "JANFEBMARAPRMAYJUNJULAUGSEPOCTNOVDEC", 36L);
  FORLIM = sysmonth * 3;
  for (k = sysmonth * 3 - 3; k <= FORLIM - 1; k++)
    fwrite(&months[k], 1, 1, logfile.f);
  printchar(32);
  printint(sysyear);
  printchar(32);
  printtwo(systime / 60);
  printchar(58);
  printtwo(systime % 60);   /*:536*/
  inputstack[inputptr] = curinput;
  printnl(798);
  l = inputstack[0].limitfield;
  if (buffer[l] == eqtb[5310].int_)
    l--;
  for (k = 1; k <= l; k++)
    print((long)buffer[k]);
  println();
  selector = oldsetting + 2;
}


/*:534*/
/*537:*/
Static Void startinput()
{
  scanfilename();
  if (curext == 338)
    curext = 791;
  packfilename(curname, curarea, curext);
  while (true) {
    beginfilereading();
    if (aopenin(&inputfile[curinput.indexfield - 1]))
      goto _L30;
    if (curarea == 338) {
      packfilename(curname, 784, curext);
      if (aopenin(&inputfile[curinput.indexfield - 1]))
	goto _L30;
    }
    endfilereading();
    promptfilename(787, 791);
  }
_L30:
  curinput.namefield = amakenamestring(&inputfile[curinput.indexfield - 1]);
  if (jobname == 0) {
    jobname = curname;
    openlogfile();
  }
  if (termoffset + strstart[curinput.namefield + 1] -
      strstart[curinput.namefield] > maxprintline - 2)
    println();
  else if (termoffset > 0 || fileoffset > 0)
    printchar(32);
  printchar(40);
  openparens++;
  slowprint((long)curinput.namefield);
  fflush(termout.f);
  P_ioresult = 0;
  curinput.statefield = 33;
  if (curinput.namefield == strptr - 1) {
    strptr--;
    poolptr = strstart[strptr];
    curinput.namefield = curname;
  }
  /*538:*/
  line = 1;
  inputln(&inputfile[curinput.indexfield - 1], false);
  firmuptheline();
  if ((unsigned long)eqtb[5310].int_ > 255)
    curinput.limitfield--;
  else
    buffer[curinput.limitfield] = eqtb[5310].int_;
  first = curinput.limitfield + 1;
  curinput.locfield = curinput.startfield;   /*:538*/
}


/*:537*/
/*560:*/
Static internalfontnumber readfontinfo(u, nom, aire, s)
halfword u;
strnumber nom, aire;
scaled s;
{
  fontindex k;
  boolean fileopened = false;
  halfword lf, lh, bc, ec, nw, nh, nd, ni, nl, nk, ne, np;
  internalfontnumber f;
  internalfontnumber g = 0;
  eightbits a, b, c, d;
  fourquarters qw;
  scaled sw, z;
  long bchlabel = 32767;
  short bchar = 256;
  long alpha = 16;
  char beta;
  fontindex FORLIM;

  /*562:*/
  /*563:*/
  if (aire == 338)
    packfilename(nom, 785, 811);
  else
    packfilename(nom, aire, 811);
  if (!bopenin(&tfmfile))
    goto _L11;
  fileopened = true;   /*:563*/
  /*565:*/
  lf = GETFBUF(tfmfile.f, eightbits);
  if (lf > 127)
    goto _L11;
  GET(tfmfile.f, eightbits);
  lf = lf * 256 + GETFBUF(tfmfile.f, eightbits);
  GET(tfmfile.f, eightbits);
  lh = GETFBUF(tfmfile.f, eightbits);
  if (lh > 127)
    goto _L11;
  GET(tfmfile.f, eightbits);
  lh = lh * 256 + GETFBUF(tfmfile.f, eightbits);
  GET(tfmfile.f, eightbits);
  bc = GETFBUF(tfmfile.f, eightbits);
  if (bc > 127)
    goto _L11;
  GET(tfmfile.f, eightbits);
  bc = bc * 256 + GETFBUF(tfmfile.f, eightbits);
  GET(tfmfile.f, eightbits);
  ec = GETFBUF(tfmfile.f, eightbits);
  if (ec > 127)
    goto _L11;
  GET(tfmfile.f, eightbits);
  ec = ec * 256 + GETFBUF(tfmfile.f, eightbits);
  if (bc > ec + 1 || ec > 255)
    goto _L11;
  if (bc > 255) {
    bc = 1;
    ec = 0;
  }
  GET(tfmfile.f, eightbits);
  nw = GETFBUF(tfmfile.f, eightbits);
  if (nw > 127)
    goto _L11;
  GET(tfmfile.f, eightbits);
  nw = nw * 256 + GETFBUF(tfmfile.f, eightbits);
  GET(tfmfile.f, eightbits);
  nh = GETFBUF(tfmfile.f, eightbits);
  if (nh > 127)
    goto _L11;
  GET(tfmfile.f, eightbits);
  nh = nh * 256 + GETFBUF(tfmfile.f, eightbits);
  GET(tfmfile.f, eightbits);
  nd = GETFBUF(tfmfile.f, eightbits);
  if (nd > 127)
    goto _L11;
  GET(tfmfile.f, eightbits);
  nd = nd * 256 + GETFBUF(tfmfile.f, eightbits);
  GET(tfmfile.f, eightbits);
  ni = GETFBUF(tfmfile.f, eightbits);
  if (ni > 127)
    goto _L11;
  GET(tfmfile.f, eightbits);
  ni = ni * 256 + GETFBUF(tfmfile.f, eightbits);
  GET(tfmfile.f, eightbits);
  nl = GETFBUF(tfmfile.f, eightbits);
  if (nl > 127)
    goto _L11;
  GET(tfmfile.f, eightbits);
  nl = nl * 256 + GETFBUF(tfmfile.f, eightbits);
  GET(tfmfile.f, eightbits);
  nk = GETFBUF(tfmfile.f, eightbits);
  if (nk > 127)
    goto _L11;
  GET(tfmfile.f, eightbits);
  nk = nk * 256 + GETFBUF(tfmfile.f, eightbits);
  GET(tfmfile.f, eightbits);
  ne = GETFBUF(tfmfile.f, eightbits);
  if (ne > 127)
    goto _L11;
  GET(tfmfile.f, eightbits);
  ne = ne * 256 + GETFBUF(tfmfile.f, eightbits);
  GET(tfmfile.f, eightbits);
  np = GETFBUF(tfmfile.f, eightbits);
  if (np > 127)
    goto _L11;
  GET(tfmfile.f, eightbits);
  np = np * 256 + GETFBUF(tfmfile.f, eightbits);
  if (lf != lh + ec - bc + nw + nh + nd + ni + nl + nk + ne + np + 7)
    goto _L11;
  if (nw == 0 || nh == 0 || nd == 0 || ni == 0)   /*:565*/
    goto _L11;
  /*566:*/
  lf += -lh - 6;
  if (np < 7)
    lf += 7 - np;
  if (fontptr == fontmax || fmemptr + lf > fontmemsize) {   /*567:*/
    printnl(262);
    print(802L);
    sprintcs(u);
    printchar(61);
    printfilename((long)nom, (long)aire, 338L);
    if (s >= 0) {
      print(741L);
      printscaled(s);
      print(397L);
    } else if (s != -1000) {
      print(803L);
      printint(-s);
    }
    print(812L);
    helpptr = 4;
    helpline[3] = 813;
    helpline[2] = 814;
    helpline[1] = 815;
    helpline[0] = 816;
    error();
    goto _L30;
  }
  /*:567*/
  f = fontptr + 1;
  charbase[f] = fmemptr - bc;
  widthbase[f] = charbase[f] + ec + 1;
  heightbase[f] = widthbase[f] + nw;
  depthbase[f] = heightbase[f] + nh;
  italicbase[f] = depthbase[f] + nd;
  ligkernbase[f] = italicbase[f] + ni;
  kernbase[f] = ligkernbase[f] + nl - 32768;
  extenbase[f] = kernbase[f] + nk + 32768;
  parambase[f] = extenbase[f] + ne;   /*:566*/
  /*568:*/
  if (lh < 2)
    goto _L11;
  GET(tfmfile.f, eightbits);
  a = GETFBUF(tfmfile.f, eightbits);
  qw.b0 = a;
  GET(tfmfile.f, eightbits);
  b = GETFBUF(tfmfile.f, eightbits);
  qw.b1 = b;
  GET(tfmfile.f, eightbits);
  c = GETFBUF(tfmfile.f, eightbits);
  qw.b2 = c;
  GET(tfmfile.f, eightbits);
  d = GETFBUF(tfmfile.f, eightbits);
  qw.b3 = d;
  fontcheck[f] = qw;
  GET(tfmfile.f, eightbits);
  z = GETFBUF(tfmfile.f, eightbits);
  if (z > 127)
    goto _L11;
  GET(tfmfile.f, eightbits);
  z = z * 256 + GETFBUF(tfmfile.f, eightbits);
  GET(tfmfile.f, eightbits);
  z = z * 256 + GETFBUF(tfmfile.f, eightbits);
  GET(tfmfile.f, eightbits);
  z = z * 16 + GETFBUF(tfmfile.f, eightbits) / 16;
  if (z < 65536L)
    goto _L11;
  while (lh > 2) {
    GET(tfmfile.f, eightbits);
    GET(tfmfile.f, eightbits);
    GET(tfmfile.f, eightbits);
    GET(tfmfile.f, eightbits);
    lh--;
  }
  fontdsize[f] = z;
  if (s != -1000) {
    if (s >= 0)
      z = s;
    else
      z = xnoverd(z, -s, 1000L);
  }
  fontsize[f] = z;   /*:568*/
  FORLIM = widthbase[f];
  /*569:*/
  for (k = fmemptr; k <= FORLIM - 1; k++) {
    GET(tfmfile.f, eightbits);
    a = GETFBUF(tfmfile.f, eightbits);
    qw.b0 = a;
    GET(tfmfile.f, eightbits);
    b = GETFBUF(tfmfile.f, eightbits);
    qw.b1 = b;
    GET(tfmfile.f, eightbits);
    c = GETFBUF(tfmfile.f, eightbits);
    qw.b2 = c;
    GET(tfmfile.f, eightbits);
    d = GETFBUF(tfmfile.f, eightbits);
    qw.b3 = d;
    fontinfo[k].qqqq = qw;
    if (a >= nw || b / 16 >= nh || (b & 15) >= nd || c / 4 >= ni)
      goto _L11;
    switch (c & 3) {

    case 1:
      if (d >= nl)
	goto _L11;
      break;

    case 3:
      if (d >= ne)
	goto _L11;
      break;

    case 2:   /*570:*/
      if (d < bc || d > ec)
	goto _L11;
      while (d < k + bc - fmemptr) {
	qw = fontinfo[charbase[f] + d].qqqq;
	if ((qw.b2 & 3) != 2)
	  goto _L45;
	d = qw.b3;
      }
      if (d == k + bc - fmemptr)
	goto _L11;
_L45: ;
      break;
      /*:570*/
    }
  }  /*:569*/
  /*571:*/
  /*572:*/
  while (z >= 8388608L) {
    z /= 2;
    alpha += alpha;
  }
  beta = 256 / alpha;
  alpha *= z;   /*:572*/
  FORLIM = ligkernbase[f];
  for (k = widthbase[f]; k <= FORLIM - 1; k++) {
    GET(tfmfile.f, eightbits);
    fread(&a, sizeof(eightbits), 1, tfmfile.f);
    fread(&b, sizeof(eightbits), 1, tfmfile.f);
    fread(&c, sizeof(eightbits), 1, tfmfile.f);
    d = GETFBUF(tfmfile.f, eightbits);
    sw = ((d * z / 256 + c * z) / 256 + b * z) / beta;
    if (a == 0)
      fontinfo[k].int_ = sw;
    else if (a == 255)
      fontinfo[k].int_ = sw - alpha;
    else
      goto _L11;
  }
  if (fontinfo[widthbase[f]].int_ != 0)
    goto _L11;
  if (fontinfo[heightbase[f]].int_ != 0)
    goto _L11;
  if (fontinfo[depthbase[f]].int_ != 0)
    goto _L11;
  if (fontinfo[italicbase[f]].int_ != 0) {   /*:571*/
    goto _L11;
    /*573:*/
  }
  if (nl > 0) {
    FORLIM = kernbase[f] + 32767;
    for (k = ligkernbase[f]; k <= FORLIM; k++) {
      GET(tfmfile.f, eightbits);
      a = GETFBUF(tfmfile.f, eightbits);
      qw.b0 = a;
      GET(tfmfile.f, eightbits);
      b = GETFBUF(tfmfile.f, eightbits);
      qw.b1 = b;
      GET(tfmfile.f, eightbits);
      c = GETFBUF(tfmfile.f, eightbits);
      qw.b2 = c;
      GET(tfmfile.f, eightbits);
      d = GETFBUF(tfmfile.f, eightbits);
      qw.b3 = d;
      fontinfo[k].qqqq = qw;
      if (a > 128) {
	if (c * 256 + d >= nl)
	  goto _L11;
	if (a == 255) {
	  if (k == ligkernbase[f])
	    bchar = b;
	}
      } else {
	if (b != bchar) {
	  if (b < bc || b > ec)
	    goto _L11;
	  qw = fontinfo[charbase[f] + b].qqqq;
	  if (qw.b0 <= 0)
	    goto _L11;
	}
	if (c < 128) {
	  if (d < bc || d > ec)
	    goto _L11;
	  qw = fontinfo[charbase[f] + d].qqqq;
	  if (qw.b0 <= 0)
	    goto _L11;
	} else if ((c - 128) * 256 + d >= nk)
	  goto _L11;
	if (a < 128) {
	  if (k - ligkernbase[f] + a + 1 >= nl)
	    goto _L11;
	}
      }
    }
    if (a == 255)
      bchlabel = c * 256 + d;
  }
  FORLIM = extenbase[f];
  for (k = kernbase[f] + 32768; k <= FORLIM - 1; k++) {
    GET(tfmfile.f, eightbits);
    fread(&a, sizeof(eightbits), 1, tfmfile.f);
    fread(&b, sizeof(eightbits), 1, tfmfile.f);
    fread(&c, sizeof(eightbits), 1, tfmfile.f);
    d = GETFBUF(tfmfile.f, eightbits);
    sw = ((d * z / 256 + c * z) / 256 + b * z) / beta;
    if (a == 0)
      fontinfo[k].int_ = sw;
    else if (a == 255)
      fontinfo[k].int_ = sw - alpha;
    else
      goto _L11;
  }  /*:573*/
  FORLIM = parambase[f];
  /*574:*/
  for (k = extenbase[f]; k <= FORLIM - 1; k++) {   /*:574*/
    GET(tfmfile.f, eightbits);
    a = GETFBUF(tfmfile.f, eightbits);
    qw.b0 = a;
    GET(tfmfile.f, eightbits);
    b = GETFBUF(tfmfile.f, eightbits);
    qw.b1 = b;
    GET(tfmfile.f, eightbits);
    c = GETFBUF(tfmfile.f, eightbits);
    qw.b2 = c;
    GET(tfmfile.f, eightbits);
    d = GETFBUF(tfmfile.f, eightbits);
    qw.b3 = d;
    fontinfo[k].qqqq = qw;
    if (a != 0) {
      if (a < bc || a > ec)
	goto _L11;
      qw = fontinfo[charbase[f] + a].qqqq;
      if (qw.b0 <= 0)
	goto _L11;
    }
    if (b != 0) {
      if (b < bc || b > ec)
	goto _L11;
      qw = fontinfo[charbase[f] + b].qqqq;
      if (qw.b0 <= 0)
	goto _L11;
    }
    if (c != 0) {
      if (c < bc || c > ec)
	goto _L11;
      qw = fontinfo[charbase[f] + c].qqqq;
      if (qw.b0 <= 0)
	goto _L11;
    }
    if (d < bc || d > ec)
      goto _L11;
    qw = fontinfo[charbase[f] + d].qqqq;
    if (qw.b0 <= 0)
      goto _L11;
  }
  /*575:*/
  for (k = 1; k <= np; k++) {
    if (k == 1) {
      GET(tfmfile.f, eightbits);
      sw = GETFBUF(tfmfile.f, eightbits);
      if (sw > 127)
	sw -= 256;
      GET(tfmfile.f, eightbits);
      sw = sw * 256 + GETFBUF(tfmfile.f, eightbits);
      GET(tfmfile.f, eightbits);
      sw = sw * 256 + GETFBUF(tfmfile.f, eightbits);
      GET(tfmfile.f, eightbits);
      fontinfo[parambase[f]].int_ = sw * 16 + GETFBUF(tfmfile.f, eightbits) / 16;
    } else {
      GET(tfmfile.f, eightbits);
      fread(&a, sizeof(eightbits), 1, tfmfile.f);
      fread(&b, sizeof(eightbits), 1, tfmfile.f);
      fread(&c, sizeof(eightbits), 1, tfmfile.f);
      d = GETFBUF(tfmfile.f, eightbits);
      sw = ((d * z / 256 + c * z) / 256 + b * z) / beta;
      if (a == 0)
	fontinfo[parambase[f] + k - 1].int_ = sw;
      else if (a == 255)
	fontinfo[parambase[f] + k - 1].int_ = sw - alpha;
      else
	goto _L11;
    }
  }
  if (BUFEOF(tfmfile.f))
    goto _L11;
  for (k = np; k <= 6; k++)   /*:575*/
    fontinfo[parambase[f] + k].int_ = 0;
  /*576:*/
  if (np >= 7)
    fontparams[f] = np;
  else
    fontparams[f] = 7;
  hyphenchar[f] = eqtb[5308].int_;
  skewchar[f] = eqtb[5309].int_;
  if (bchlabel < nl)
    bcharlabel[f] = bchlabel + ligkernbase[f];
  else
    bcharlabel[f] = 0;
  fontbchar[f] = bchar;
  fontfalsebchar[f] = bchar;
  if (bchar <= ec) {
    if (bchar >= bc) {
      qw = fontinfo[charbase[f] + bchar].qqqq;
      if (qw.b0 > 0)
	fontfalsebchar[f] = 256;
    }
  }
  fontname[f] = nom;
  fontarea[f] = aire;
  fontbc[f] = bc;
  fontec[f] = ec;
  fontglue[f] = 0;
  parambase[f]--;
  fmemptr += lf;
  fontptr = f;
  g = f;
  goto _L30;   /*:576*/
  /*:562*/
_L11:   /*561:*/
  printnl(262);
  print(802L);
  sprintcs(u);
  printchar(61);
  printfilename((long)nom, (long)aire, 338L);
  if (s >= 0) {
    print(741L);
    printscaled(s);
    print(397L);
  } else if (s != -1000) {
    print(803L);
    printint(-s);
  }
  if (fileopened)
    print(804L);
  else
    print(805L);
  helpptr = 5;
  helpline[4] = 806;
  helpline[3] = 807;
  helpline[2] = 808;
  helpline[1] = 809;
  helpline[0] = 810;   /*:561*/
  error();
_L30:
  if (fileopened)
    bclose(&tfmfile);
  return g;
}


/*:560*/
/*581:*/
Static Void charwarning(f, c)
internalfontnumber f;
eightbits c;
{
  if (eqtb[5297].int_ <= 0)
    return;
  begindiagnostic();
  printnl(825);
  print((long)c);
  print(826L);
  slowprint((long)fontname[f]);
  printchar(33);
  enddiagnostic(false);
}


/*:581*/
/*582:*/
Static halfword newcharacter(f, c)
internalfontnumber f;
eightbits c;
{
  halfword Result, p;

  if (fontbc[f] <= c) {
    if (fontec[f] >= c) {
      if (fontinfo[charbase[f] + c].qqqq.b0 > 0) {
	p = getavail();
	mem[p - memmin].hh.UU.U2.b0 = f;
	mem[p - memmin].hh.UU.U2.b1 = c;
	Result = p;
	goto _L10;
      }
    }
  }
  charwarning(f, c);
  Result = 0;
_L10:
  return Result;
}


/*:582*/
/*597:*/
Static Void writedvi(a, b)
dviindex a, b;
{
  dviindex k;

  for (k = a; k <= b; k++)
    fwrite(&dvibuf[k], sizeof(eightbits), 1, dvifile.f);
}


/*:597*/
/*598:*/
Static Void dviswap()
{
  if (dvilimit == dvibufsize) {
    writedvi(0, halfbuf - 1);
    dvilimit = halfbuf;
    dvioffset += dvibufsize;
    dviptr = 0;
  } else {
    writedvi(halfbuf, (int)(dvibufsize - 1));
    dvilimit = dvibufsize;
  }
  dvigone += halfbuf;
}


/*:598*/
/*600:*/
Static Void dvifour(x)
long x;
{
  if (x >= 0) {
    dvibuf[dviptr] = x / 16777216L;
    dviptr++;
    if (dviptr == dvilimit)
      dviswap();
  } else {
    x += 1073741824L;
    x += 1073741824L;
    dvibuf[dviptr] = x / 16777216L + 128;
    dviptr++;
    if (dviptr == dvilimit)
      dviswap();
  }
  x %= 16777216L;
  dvibuf[dviptr] = x / 65536L;
  dviptr++;
  if (dviptr == dvilimit)
    dviswap();
  x %= 65536L;
  dvibuf[dviptr] = x / 256;
  dviptr++;
  if (dviptr == dvilimit)
    dviswap();
  dvibuf[dviptr] = x & 255;
  dviptr++;
  if (dviptr == dvilimit)
    dviswap();
}


/*:600*/
/*601:*/
Static Void dvipop(l)
long l;
{
  if (l == dvioffset + dviptr && dviptr > 0) {
    dviptr--;
    return;
  }
  dvibuf[dviptr] = 142;
  dviptr++;
  if (dviptr == dvilimit)
    dviswap();
}


/*:601*/
/*602:*/
Static Void dvifontdef(f)
internalfontnumber f;
{
  poolpointer k, FORLIM;

  dvibuf[dviptr] = 243;
  dviptr++;
  if (dviptr == dvilimit)
    dviswap();
  dvibuf[dviptr] = f - 1;
  dviptr++;
  if (dviptr == dvilimit)
    dviswap();
  dvibuf[dviptr] = fontcheck[f].b0;
  dviptr++;
  if (dviptr == dvilimit)
    dviswap();
  dvibuf[dviptr] = fontcheck[f].b1;
  dviptr++;
  if (dviptr == dvilimit)
    dviswap();
  dvibuf[dviptr] = fontcheck[f].b2;
  dviptr++;
  if (dviptr == dvilimit)
    dviswap();
  dvibuf[dviptr] = fontcheck[f].b3;
  dviptr++;
  if (dviptr == dvilimit)
    dviswap();
  dvifour(fontsize[f]);
  dvifour(fontdsize[f]);
  dvibuf[dviptr] = strstart[fontarea[f] + 1] - strstart[fontarea[f]];
  dviptr++;
  if (dviptr == dvilimit)
    dviswap();
  dvibuf[dviptr] = strstart[fontname[f] + 1] - strstart[fontname[f]];
  dviptr++;
  if (dviptr == dvilimit)
    dviswap();
  FORLIM = strstart[fontarea[f] + 1];
  /*603:*/
  for (k = strstart[fontarea[f]]; k <= FORLIM - 1; k++) {
    dvibuf[dviptr] = strpool[k];
    dviptr++;
    if (dviptr == dvilimit)
      dviswap();
  }
  FORLIM = strstart[fontname[f] + 1];
  for (k = strstart[fontname[f]]; k <= FORLIM - 1; k++) {   /*:603*/
    dvibuf[dviptr] = strpool[k];
    dviptr++;
    if (dviptr == dvilimit)
      dviswap();
  }
}


/*:602*/
/*607:*/
Static Void movement(w, o)
scaled w;
eightbits o;
{
  smallnumber mstate = 0;
  halfword p, q;
  long k;

  q = getnode(3L);
  mem[q - memmin + 1].int_ = w;
  mem[q - memmin + 2].int_ = dvioffset + dviptr;
  if (o == 157) {
    mem[q - memmin].hh.rh = downptr;
    downptr = q;
  } else {
    mem[q - memmin].hh.rh = rightptr;
    rightptr = q;
  }
  /*611:*/
  p = mem[q - memmin].hh.rh;
  while (p != 0) {
    if (mem[p - memmin + 1].int_ == w) {   /*612:*/
      switch (mstate + mem[p - memmin].hh.UU.lh) {   /*:612*/

      case 3:
      case 4:
      case 15:
      case 16:
	if (mem[p - memmin + 2].int_ < dvigone)
	  goto _L45;
	else {
	  k = mem[p - memmin + 2].int_ - dvioffset;
	  if (k < 0)
	    k += dvibufsize;
	  dvibuf[k] += 5;
	  mem[p - memmin].hh.UU.lh = 1;
	  goto _L40;
	}
	break;

      /*613:*/
      /*:613*/
      case 5:
      case 9:
      case 11:
	if (mem[p - memmin + 2].int_ < dvigone)
	  goto _L45;
	else {
	  k = mem[p - memmin + 2].int_ - dvioffset;
	  if (k < 0)
	    k += dvibufsize;
	  dvibuf[k] += 10;
	  mem[p - memmin].hh.UU.lh = 2;
	  goto _L40;
	}
	break;

      /*614:*/
      /*:614*/
      case 1:
      case 2:
      case 8:
      case 13:
	goto _L40;
	break;
      }
    } else {
      switch (mstate + mem[p - memmin].hh.UU.lh) {

      case 1:
	mstate = 6;
	break;

      case 2:
	mstate = 12;
	break;

      case 8:
      case 13:
	goto _L45;
	break;
      }
    }
    p = mem[p - memmin].hh.rh;
  }
_L45:   /*:611*/
  /*610:*/
  mem[q - memmin].hh.UU.lh = 3;
  if (labs(w) >= 8388608L) {
    dvibuf[dviptr] = o + 3;
    dviptr++;
    if (dviptr == dvilimit)
      dviswap();
    dvifour(w);
    goto _L10;
  }
  if (labs(w) >= 32768L) {
    dvibuf[dviptr] = o + 2;
    dviptr++;
    if (dviptr == dvilimit)
      dviswap();
    if (w < 0)
      w += 16777216L;
    dvibuf[dviptr] = w / 65536L;
    dviptr++;
    if (dviptr == dvilimit)
      dviswap();
    w %= 65536L;
    goto _L2;
  }
  if (labs(w) >= 128) {
    dvibuf[dviptr] = o + 1;
    dviptr++;
    if (dviptr == dvilimit)
      dviswap();
    if (w < 0)
      w += 65536L;
    goto _L2;
  }
  dvibuf[dviptr] = o;
  dviptr++;
  if (dviptr == dvilimit)
    dviswap();
  if (w < 0)
    w += 256;
  goto _L1;
_L2:
  dvibuf[dviptr] = w / 256;
  dviptr++;
  if (dviptr == dvilimit)
    dviswap();
_L1:
  dvibuf[dviptr] = w & 255;
  dviptr++;
  if (dviptr == dvilimit)
    dviswap();
  goto _L10;   /*:610*/
_L40:   /*609:*/
  mem[q - memmin].hh.UU.lh = mem[p - memmin].hh.UU.lh;
  if (mem[q - memmin].hh.UU.lh == 1) {
    dvibuf[dviptr] = o + 4;
    dviptr++;
    if (dviptr == dvilimit)
      dviswap();
    while (mem[q - memmin].hh.rh != p) {
      q = mem[q - memmin].hh.rh;
      switch (mem[q - memmin].hh.UU.lh) {

      case 3:
	mem[q - memmin].hh.UU.lh = 5;
	break;

      case 4:
	mem[q - memmin].hh.UU.lh = 6;
	break;
      }
    }
  } else {
    dvibuf[dviptr] = o + 9;
    dviptr++;
    if (dviptr == dvilimit)
      dviswap();
    while (mem[q - memmin].hh.rh != p) {
      q = mem[q - memmin].hh.rh;
      switch (mem[q - memmin].hh.UU.lh) {

      case 3:
	mem[q - memmin].hh.UU.lh = 4;
	break;

      case 5:
	mem[q - memmin].hh.UU.lh = 6;
	break;
      }
    }
  }
  /*:609*/
_L10: ;
}


/*:607*/
/*615:*/
Static Void prunemovements(l)
long l;
{
  halfword p;

  while (downptr != 0) {
    if (mem[downptr - memmin + 2].int_ < l)
      goto _L30;
    p = downptr;
    downptr = mem[p - memmin].hh.rh;
    freenode(p, 3);
  }
_L30:
  while (rightptr != 0) {
    if (mem[rightptr - memmin + 2].int_ < l)
      goto _L10;
    p = rightptr;
    rightptr = mem[p - memmin].hh.rh;
    freenode(p, 3);
  }
_L10: ;
}


/*:615*/
/*618:*/
Static Void vlistout PV();


/*:618*/
/*619:*/
/*1368:*/
Static Void specialout(p)
halfword p;
{
  char oldsetting;
  poolpointer k, FORLIM;

  if (curh != dvih) {
    movement(curh - dvih, 143);
    dvih = curh;
  }
  if (curv != dviv) {
    movement(curv - dviv, 157);
    dviv = curv;
  }
  oldsetting = selector;
  selector = 21;
  showtokenlist((long)mem[mem[p - memmin + 1].hh.rh - memmin].hh.rh, 0L,
		(long)(poolsize - poolptr));
  selector = oldsetting;
  if (poolptr + 1 > poolsize)
    overflow(257, (long)(poolsize - initpoolptr));
  if (poolptr - strstart[strptr] < 256) {
    dvibuf[dviptr] = 239;
    dviptr++;
    if (dviptr == dvilimit)
      dviswap();
    dvibuf[dviptr] = poolptr - strstart[strptr];
    dviptr++;
    if (dviptr == dvilimit)
      dviswap();
  } else {
    dvibuf[dviptr] = 242;
    dviptr++;
    if (dviptr == dvilimit)
      dviswap();
    dvifour((long)(poolptr - strstart[strptr]));
  }
  FORLIM = poolptr;
  for (k = strstart[strptr]; k <= FORLIM - 1; k++) {
    dvibuf[dviptr] = strpool[k];
    dviptr++;
    if (dviptr == dvilimit)
      dviswap();
  }
  poolptr = strstart[strptr];
}


/*:1368*/
/*1370:*/
Static Void writeout(p)
halfword p;
{   /*1371:*/
  char oldsetting;
  long oldmode;
  smallnumber j;
  halfword q, r;

  q = getavail();
  mem[q - memmin].hh.UU.lh = 637;
  r = getavail();
  mem[q - memmin].hh.rh = r;
  mem[r - memmin].hh.UU.lh = 6717;
  begintokenlist(q, 4);
  begintokenlist(mem[p - memmin + 1].hh.rh, 15);
  q = getavail();
  mem[q - memmin].hh.UU.lh = 379;
  begintokenlist(q, 4);
  oldmode = curlist.modefield;
  curlist.modefield = 0;
  curcs = writeloc;
  q = scantoks(false, true);
  gettoken();
  if (curtok != 6717) {   /*1372:*/
    printnl(262);
    print(1297L);
    helpptr = 2;
    helpline[1] = 1298;
    helpline[0] = 1012;
    error();
    do {
      gettoken();
    } while (curtok != 6717);
  }
  /*:1372*/
  curlist.modefield = oldmode;   /*:1371*/
  endtokenlist();
  oldsetting = selector;
  j = mem[p - memmin + 1].hh.UU.lh;
  if (writeopen[j])
    selector = j;
  else {
    if (j == 17 && selector == 19)
      selector = 18;
    printnl(338);
  }
  tokenshow(defref);
  println();
  flushlist(defref);
  selector = oldsetting;
}


/*:1370*/
/*1373:*/
Static Void outwhat(p)
halfword p;
{
  smallnumber j;

  switch (mem[p - memmin].hh.UU.U2.b1) {

  case 0:
  case 1:
  case 2:   /*1374:*/
    if (!doingleaders) {   /*:1374*/
      j = mem[p - memmin + 1].hh.UU.lh;
      if (mem[p - memmin].hh.UU.U2.b1 == 1)
	writeout(p);
      else {
	if (writeopen[j])
	  aclose(&writefile[j]);
	if (mem[p - memmin].hh.UU.U2.b1 == 2)
	  writeopen[j] = false;
	else if (j < 16) {
	  curname = mem[p - memmin + 1].hh.rh;
	  curarea = mem[p - memmin + 2].hh.UU.lh;
	  curext = mem[p - memmin + 2].hh.rh;
	  if (curext == 338)
	    curext = 791;
	  packfilename(curname, curarea, curext);
	  while (!aopenout(&writefile[j]))
	    promptfilename(1300, 791);
	  writeopen[j] = true;
	}
      }
    }
    break;

  case 3:
    specialout(p);
    break;

  case 4:
    /* blank case */
    break;

  default:
    confusion(1299);
    break;
  }
}


/*:1373*/
Static Void hlistout()
{
  scaled baseline, leftedge, saveh, savev, leaderwd, lx, edge;
  halfword thisbox;
  glueord gorder;
  char gsign;
  halfword p;
  long saveloc;
  halfword leaderbox;
  boolean outerdoingleaders;
  double gluetemp;
  double curglue = 0.0;
  scaled curg = 0;

  thisbox = tempptr;
  gorder = mem[thisbox - memmin + 5].hh.UU.U2.b1;
  gsign = mem[thisbox - memmin + 5].hh.UU.U2.b0;
  p = mem[thisbox - memmin + 5].hh.rh;
  curs++;
  if (curs > 0) {
    dvibuf[dviptr] = 141;
    dviptr++;
    if (dviptr == dvilimit)
      dviswap();
  }
  if (curs > maxpush)
    maxpush = curs;
  saveloc = dvioffset + dviptr;
  baseline = curv;
  leftedge = curh;
  while (p != 0) {   /*620:*/
_L21:
    if (p >= himemmin) {
      if (curh != dvih) {
	movement(curh - dvih, 143);
	dvih = curh;
      }
      if (curv != dviv) {
	movement(curv - dviv, 157);
	dviv = curv;
      }
      do {
	f = mem[p - memmin].hh.UU.U2.b0;
	c = mem[p - memmin].hh.UU.U2.b1;
	if (f != dvif) {   /*621:*/
	  if (!fontused[f]) {
	    dvifontdef(f);
	    fontused[f] = true;
	  }
	  if (f <= 64) {
	    dvibuf[dviptr] = f + 170;
	    dviptr++;
	    if (dviptr == dvilimit)
	      dviswap();
	  } else {
	    dvibuf[dviptr] = 235;
	    dviptr++;
	    if (dviptr == dvilimit)
	      dviswap();
	    dvibuf[dviptr] = f - 1;
	    dviptr++;
	    if (dviptr == dvilimit)
	      dviswap();
	  }
	  dvif = f;
	}
	/*:621*/
	if (c >= 128) {
	  dvibuf[dviptr] = 128;
	  dviptr++;
	  if (dviptr == dvilimit)
	    dviswap();
	}
	dvibuf[dviptr] = c;
	dviptr++;
	if (dviptr == dvilimit)
	  dviswap();
	curh += fontinfo[widthbase[f] + fontinfo[charbase[f] + c].qqqq.b0].int_;
	p = mem[p - memmin].hh.rh;
      } while (p >= himemmin);
      dvih = curh;
      continue;
    }
    switch (mem[p - memmin].hh.UU.U2.b0) {

    case 0:
    case 1:   /*623:*/
      if (mem[p - memmin + 5].hh.rh == 0)
	curh += mem[p - memmin + 1].int_;
      else {
	saveh = dvih;
	savev = dviv;
	curv = baseline + mem[p - memmin + 4].int_;
	tempptr = p;
	edge = curh;
	if (mem[p - memmin].hh.UU.U2.b0 == 1)
	  vlistout();
	else
	  hlistout();
	dvih = saveh;
	dviv = savev;
	curh = edge + mem[p - memmin + 1].int_;
	curv = baseline;
      }
      break;

    /*:623*/
    case 2:
      ruleht = mem[p - memmin + 3].int_;
      ruledp = mem[p - memmin + 2].int_;
      rulewd = mem[p - memmin + 1].int_;
      goto _L14;
      break;

    case 8:   /*1367:*/
      outwhat(p);
      break;
      /*:1367*/

    case 10:   /*625:*/
      g = mem[p - memmin + 1].hh.UU.lh;
      rulewd = mem[g - memmin + 1].int_ - curg;
      if (gsign != 0) {
	if (gsign == 1) {
	  if (mem[g - memmin].hh.UU.U2.b0 == gorder) {
	    curglue += mem[g - memmin + 2].int_;
	    gluetemp = mem[thisbox - memmin + 6].gr * curglue;
	    if (gluetemp > 1000000000.0)
	      gluetemp = 1000000000.0;
	    else if (gluetemp < -1000000000.0)
	      gluetemp = -1000000000.0;
	    curg = (long)floor(gluetemp + 0.5);
	  }
	} else if (mem[g - memmin].hh.UU.U2.b1 == gorder) {
	  curglue -= mem[g - memmin + 3].int_;
	  gluetemp = mem[thisbox - memmin + 6].gr * curglue;
	  if (gluetemp > 1000000000.0)
	    gluetemp = 1000000000.0;
	  else if (gluetemp < -1000000000.0)
	    gluetemp = -1000000000.0;
	  curg = (long)floor(gluetemp + 0.5);
	}
      }
      rulewd += curg;
      if (mem[p - memmin].hh.UU.U2.b1 >= 100) {   /*626:*/
	leaderbox = mem[p - memmin + 1].hh.rh;
	if (mem[leaderbox - memmin].hh.UU.U2.b0 == 2) {
	  ruleht = mem[leaderbox - memmin + 3].int_;
	  ruledp = mem[leaderbox - memmin + 2].int_;
	  goto _L14;
	}
	leaderwd = mem[leaderbox - memmin + 1].int_;
	if (leaderwd > 0 && rulewd > 0) {
	  rulewd += 10;
	  edge = curh + rulewd;
	  lx = 0;
	  /*627:*/
	  if (mem[p - memmin].hh.UU.U2.b1 == 100) {
	    saveh = curh;
	    curh = leftedge + leaderwd * ((curh - leftedge) / leaderwd);
	    if (curh < saveh)
	      curh += leaderwd;
	  } else {
	    lq = rulewd / leaderwd;
	    lr = rulewd % leaderwd;
	    if (mem[p - memmin].hh.UU.U2.b1 == 101)
	      curh += lr / 2;
	    else {
	      lx = lr / (lq + 1);
	      curh += (lr - (lq - 1) * lx) / 2;
	    }
	  }
	  /*:627*/
	  while (curh + leaderwd <= edge) {   /*628:*/
	    curv = baseline + mem[leaderbox - memmin + 4].int_;
	    if (curv != dviv) {
	      movement(curv - dviv, 157);
	      dviv = curv;
	    }
	    savev = dviv;
	    if (curh != dvih) {
	      movement(curh - dvih, 143);
	      dvih = curh;
	    }
	    saveh = dvih;
	    tempptr = leaderbox;
	    outerdoingleaders = doingleaders;
	    doingleaders = true;
	    if (mem[leaderbox - memmin].hh.UU.U2.b0 == 1)
	      vlistout();
	    else
	      hlistout();
	    doingleaders = outerdoingleaders;
	    dviv = savev;
	    dvih = saveh;
	    curv = baseline;
	    curh = saveh + leaderwd + lx;
	  }
	  /*:628*/
	  curh = edge - 10;
	  goto _L15;
	}
      }  /*:626*/
      goto _L13;
      break;
      /*:625*/

    case 11:
    case 9:
      curh += mem[p - memmin + 1].int_;
      break;

    case 6:   /*652:*/
      mem[29988 - memmin] = mem[p - memmin + 1];
      mem[29988 - memmin].hh.rh = mem[p - memmin].hh.rh;
      p = 29988;
      goto _L21;
      break;
      /*:652*/
    }
    goto _L15;
_L14:   /*624:*/
    if (ruleht == -1073741824L)
      ruleht = mem[thisbox - memmin + 3].int_;
    if (ruledp == -1073741824L)
      ruledp = mem[thisbox - memmin + 2].int_;
    ruleht += ruledp;
    if (ruleht > 0 && rulewd > 0) {   /*:624*/
      if (curh != dvih) {
	movement(curh - dvih, 143);
	dvih = curh;
      }
      curv = baseline + ruledp;
      if (curv != dviv) {
	movement(curv - dviv, 157);
	dviv = curv;
      }
      dvibuf[dviptr] = 132;
      dviptr++;
      if (dviptr == dvilimit)
	dviswap();
      dvifour(ruleht);
      dvifour(rulewd);
      curv = baseline;
      dvih += rulewd;
    }
_L13:
    curh += rulewd;
_L15:
    p = mem[p - memmin].hh.rh;
  }
  /*622:*/
  /*:622*/
  /*:620*/
  prunemovements(saveloc);
  if (curs > 0)
    dvipop(saveloc);
  curs--;
}


/*:619*/
/*629:*/
Static Void vlistout()
{
  scaled leftedge, topedge, saveh, savev, leaderht, lx, edge;
  halfword thisbox;
  glueord gorder;
  char gsign;
  halfword p;
  long saveloc;
  halfword leaderbox;
  boolean outerdoingleaders;
  double gluetemp;
  double curglue = 0.0;
  scaled curg = 0;

  thisbox = tempptr;
  gorder = mem[thisbox - memmin + 5].hh.UU.U2.b1;
  gsign = mem[thisbox - memmin + 5].hh.UU.U2.b0;
  p = mem[thisbox - memmin + 5].hh.rh;
  curs++;
  if (curs > 0) {
    dvibuf[dviptr] = 141;
    dviptr++;
    if (dviptr == dvilimit)
      dviswap();
  }
  if (curs > maxpush)
    maxpush = curs;
  saveloc = dvioffset + dviptr;
  leftedge = curh;
  curv -= mem[thisbox - memmin + 3].int_;
  topedge = curv;
  while (p != 0) {   /*630:*/
    if (p >= himemmin)
      confusion(828);
    else {   /*632:*/
      switch (mem[p - memmin].hh.UU.U2.b0) {

      case 0:
      case 1:
	if (mem[p - memmin + 5].hh.rh == 0)
	  curv += mem[p - memmin + 3].int_ + mem[p - memmin + 2].int_;
	else {
	  curv += mem[p - memmin + 3].int_;
	  if (curv != dviv) {
	    movement(curv - dviv, 157);
	    dviv = curv;
	  }
	  saveh = dvih;
	  savev = dviv;
	  curh = leftedge + mem[p - memmin + 4].int_;
	  tempptr = p;
	  if (mem[p - memmin].hh.UU.U2.b0 == 1)
	    vlistout();
	  else
	    hlistout();
	  dvih = saveh;
	  dviv = savev;
	  curv = savev + mem[p - memmin + 2].int_;
	  curh = leftedge;
	}
	break;

      /*:632*/
      case 2:
	ruleht = mem[p - memmin + 3].int_;
	ruledp = mem[p - memmin + 2].int_;
	rulewd = mem[p - memmin + 1].int_;
	goto _L14;
	break;

      case 8:   /*1366:*/
	outwhat(p);
	break;
	/*:1366*/

      case 10:   /*634:*/
	g = mem[p - memmin + 1].hh.UU.lh;
	ruleht = mem[g - memmin + 1].int_ - curg;
	if (gsign != 0) {
	  if (gsign == 1) {
	    if (mem[g - memmin].hh.UU.U2.b0 == gorder) {
	      curglue += mem[g - memmin + 2].int_;
	      gluetemp = mem[thisbox - memmin + 6].gr * curglue;
	      if (gluetemp > 1000000000.0)
		gluetemp = 1000000000.0;
	      else if (gluetemp < -1000000000.0)
		gluetemp = -1000000000.0;
	      curg = (long)floor(gluetemp + 0.5);
	    }
	  } else if (mem[g - memmin].hh.UU.U2.b1 == gorder) {
	    curglue -= mem[g - memmin + 3].int_;
	    gluetemp = mem[thisbox - memmin + 6].gr * curglue;
	    if (gluetemp > 1000000000.0)
	      gluetemp = 1000000000.0;
	    else if (gluetemp < -1000000000.0)
	      gluetemp = -1000000000.0;
	    curg = (long)floor(gluetemp + 0.5);
	  }
	}
	ruleht += curg;
	if (mem[p - memmin].hh.UU.U2.b1 >= 100) {   /*635:*/
	  leaderbox = mem[p - memmin + 1].hh.rh;
	  if (mem[leaderbox - memmin].hh.UU.U2.b0 == 2) {
	    rulewd = mem[leaderbox - memmin + 1].int_;
	    ruledp = 0;
	    goto _L14;
	  }
	  leaderht = mem[leaderbox - memmin + 3].int_ +
		     mem[leaderbox - memmin + 2].int_;
	  if (leaderht > 0 && ruleht > 0) {
	    ruleht += 10;
	    edge = curv + ruleht;
	    lx = 0;
	    /*636:*/
	    if (mem[p - memmin].hh.UU.U2.b1 == 100) {
	      savev = curv;
	      curv = topedge + leaderht * ((curv - topedge) / leaderht);
	      if (curv < savev)
		curv += leaderht;
	    } else {
	      lq = ruleht / leaderht;
	      lr = ruleht % leaderht;
	      if (mem[p - memmin].hh.UU.U2.b1 == 101)
		curv += lr / 2;
	      else {
		lx = lr / (lq + 1);
		curv += (lr - (lq - 1) * lx) / 2;
	      }
	    }
	    /*:636*/
	    while (curv + leaderht <= edge) {   /*637:*/
	      curh = leftedge + mem[leaderbox - memmin + 4].int_;
	      if (curh != dvih) {
		movement(curh - dvih, 143);
		dvih = curh;
	      }
	      saveh = dvih;
	      curv += mem[leaderbox - memmin + 3].int_;
	      if (curv != dviv) {
		movement(curv - dviv, 157);
		dviv = curv;
	      }
	      savev = dviv;
	      tempptr = leaderbox;
	      outerdoingleaders = doingleaders;
	      doingleaders = true;
	      if (mem[leaderbox - memmin].hh.UU.U2.b0 == 1)
		vlistout();
	      else
		hlistout();
	      doingleaders = outerdoingleaders;
	      dviv = savev;
	      dvih = saveh;
	      curh = leftedge;
	      curv = savev - mem[leaderbox - memmin + 3].int_ + leaderht + lx;
	    }
	    /*:637*/
	    curv = edge - 10;
	    goto _L15;
	  }
	}
	/*:635*/
	goto _L13;
	break;
	/*:634*/

      case 11:
	curv += mem[p - memmin + 1].int_;
	break;
      }
      goto _L15;
_L14:   /*633:*/
      if (rulewd == -1073741824L)
	rulewd = mem[thisbox - memmin + 1].int_;
      ruleht += ruledp;
      curv += ruleht;
      if (ruleht > 0 && rulewd > 0) {
	if (curh != dvih) {
	  movement(curh - dvih, 143);
	  dvih = curh;
	}
	if (curv != dviv) {
	  movement(curv - dviv, 157);
	  dviv = curv;
	}
	dvibuf[dviptr] = 137;
	dviptr++;
	if (dviptr == dvilimit)
	  dviswap();
	dvifour(ruleht);
	dvifour(rulewd);
      }
      goto _L15;   /*:633*/
_L13:
      curv += ruleht;
    }
    /*631:*/
    /*:631*/
_L15:
    p = mem[p - memmin].hh.rh;
  }
  /*:630*/
  prunemovements(saveloc);
  if (curs > 0)
    dvipop(saveloc);
  curs--;
}


/*:629*/
/*638:*/
Static Void shipout(p)
halfword p;
{
  long pageloc;
  long j = 9;
  long k;
  poolpointer s;
  char oldsetting;
  poolpointer FORLIM;

  if (eqtb[5296].int_ > 0) {
    printnl(338);
    println();
    print(829L);
  }
  if (termoffset > maxprintline - 9)
    println();
  else if (termoffset > 0 || fileoffset > 0)
    printchar(32);
  printchar(91);
  while (eqtb[j+5317].int_ == 0 && j > 0)
    j--;
  for (k = 0; k <= j; k++) {
    printint(eqtb[k+5317].int_);
    if (k < j)
      printchar(46);
  }
  fflush(termout.f);
  P_ioresult = 0;
  if (eqtb[5296].int_ > 0) {
    printchar(93);
    begindiagnostic();
    showbox(p);
    enddiagnostic(true);
  }
  /*640:*/
  /*641:*/
  if (mem[p - memmin + 3].int_ > 1073741823L ||
      mem[p - memmin + 2].int_ > 1073741823L ||
      mem[p - memmin + 3].int_ + mem[p - memmin + 2].int_ + eqtb[5848].int_ >
      1073741823L ||
      mem[p - memmin + 1].int_ + eqtb[5847].int_ > 1073741823L) {
    printnl(262);
    print(833L);
    helpptr = 2;
    helpline[1] = 834;
    helpline[0] = 835;
    error();
    if (eqtb[5296].int_ <= 0) {
      begindiagnostic();
      printnl(836);
      showbox(p);
      enddiagnostic(true);
    }
    goto _L30;
  }
  if (mem[p - memmin + 3].int_ + mem[p - memmin + 2].int_ + eqtb[5848].int_ >
      maxv)
    maxv = mem[p - memmin + 3].int_ + mem[p - memmin + 2].int_ + eqtb[5848].int_;
  if (mem[p - memmin + 1].int_ + eqtb[5847].int_ > maxh)   /*617:*/
    maxh = mem[p - memmin + 1].int_ + eqtb[5847].int_;   /*:641*/
  dvih = 0;
  dviv = 0;
  curh = eqtb[5847].int_;
  dvif = 0;
  if (outputfilename == 0) {
    if (jobname == 0)
      openlogfile();
    packjobname(794);
    while (!bopenout(&dvifile))
      promptfilename(795, 794);
    outputfilename = bmakenamestring(&dvifile);
  }
  if (totalpages == 0) {   /*:617*/
    dvibuf[dviptr] = 247;
    dviptr++;
    if (dviptr == dvilimit)
      dviswap();
    dvibuf[dviptr] = 2;
    dviptr++;
    if (dviptr == dvilimit)
      dviswap();
    dvifour(25400000L);
    dvifour(473628672L);
    preparemag();
    dvifour(eqtb[5279].int_);
    oldsetting = selector;
    selector = 21;
    print(827L);
    printint(eqtb[5285].int_);
    printchar(46);
    printtwo(eqtb[5284].int_);
    printchar(46);
    printtwo(eqtb[5283].int_);
    printchar(58);
    printtwo(eqtb[5282].int_ / 60);
    printtwo(eqtb[5282].int_ % 60);
    selector = oldsetting;
    dvibuf[dviptr] = poolptr - strstart[strptr];
    dviptr++;
    if (dviptr == dvilimit)
      dviswap();
    FORLIM = poolptr;
    for (s = strstart[strptr]; s <= FORLIM - 1; s++) {
      dvibuf[dviptr] = strpool[s];
      dviptr++;
      if (dviptr == dvilimit)
	dviswap();
    }
    poolptr = strstart[strptr];
  }
  pageloc = dvioffset + dviptr;
  dvibuf[dviptr] = 139;
  dviptr++;
  if (dviptr == dvilimit)
    dviswap();
  for (k = 5317; k <= 5326; k++)
    dvifour(eqtb[k].int_);
  dvifour(lastbop);
  lastbop = pageloc;
  curv = mem[p - memmin + 3].int_ + eqtb[5848].int_;
  tempptr = p;
  if (mem[p - memmin].hh.UU.U2.b0 == 1)
    vlistout();
  else
    hlistout();
  dvibuf[dviptr] = 140;
  dviptr++;
  if (dviptr == dvilimit)
    dviswap();
  totalpages++;
  curs = -1;
_L30:   /*:640*/
  if (eqtb[5296].int_ <= 0)
    printchar(93);
  deadcycles = 0;
  fflush(termout.f);
  P_ioresult = 0;
  /*639:*/
  /*if eqtb[5294].int>1 then begin printnl(830);printint(varused);
printchar(38);printint(dynused);printchar(59);end;*/
  flushnodelist(p);   /*:639*/
  /*if eqtb[5294].int>1 then begin print(831);printint(varused);
printchar(38);printint(dynused);print(832);
printint(himemmin-lomemmax-1);println;end;*/
}


/*:638*/
/*645:*/
Static Void scanspec(c, threecodes)
groupcode c;
boolean threecodes;
{
  long s;
  char speccode;

  if (threecodes)
    s = savestack[saveptr].int_;
  if (scankeyword(842))
    speccode = 0;
  else if (scankeyword(843))
    speccode = 1;
  else {
    speccode = 1;
    curval = 0;
    goto _L40;
  }
  scandimen(false, false, false);
_L40:
  if (threecodes) {
    savestack[saveptr].int_ = s;
    saveptr++;
  }
  savestack[saveptr].int_ = speccode;
  savestack[saveptr+1].int_ = curval;
  saveptr += 2;
  newsavelevel(c);
  scanleftbrace();
}


/*:645*/
/*649:*/
Static halfword hpack(p, w, m)
halfword p;
scaled w;
smallnumber m;
{
  halfword r, q, g;
  scaled h = 0, d = 0, x = 0;
  scaled s;
  glueord o;
  internalfontnumber f;
  fourquarters i;
  eightbits hd;

  lastbadness = 0;
  r = getnode(7L);
  mem[r - memmin].hh.UU.U2.b0 = 0;
  mem[r - memmin].hh.UU.U2.b1 = 0;
  mem[r - memmin + 4].int_ = 0;
  q = r + 5;
  mem[q - memmin].hh.rh = p;
  /*650:*/
  totalstretch[0] = 0;
  totalshrink[0] = 0;
  totalstretch[1] = 0;
  totalshrink[1] = 0;
  totalstretch[2] = 0;
  totalshrink[2] = 0;
  totalstretch[3] = 0;
  totalshrink[3] = 0;   /*:650*/
  while (p != 0) {   /*651:*/
_L21:
    while (p >= himemmin) {   /*654:*/
      f = mem[p - memmin].hh.UU.U2.b0;
      i = fontinfo[charbase[f] + mem[p - memmin].hh.UU.U2.b1].qqqq;
      hd = i.b1;
      x += fontinfo[widthbase[f] + i.b0].int_;
      s = fontinfo[heightbase[f] + hd / 16].int_;
      if (s > h)
	h = s;
      s = fontinfo[depthbase[f] + (hd & 15)].int_;
      if (s > d)
	d = s;
      p = mem[p - memmin].hh.rh;
    }  /*:654*/
    if (p == 0)
      break;
    switch (mem[p - memmin].hh.UU.U2.b0) {

    case 0:
    case 1:
    case 2:
    case 13:   /*653:*/
      x += mem[p - memmin + 1].int_;
      if (mem[p - memmin].hh.UU.U2.b0 >= 2)
	s = 0;
      else
	s = mem[p - memmin + 4].int_;
      if (mem[p - memmin + 3].int_ - s > h)
	h = mem[p - memmin + 3].int_ - s;
      if (mem[p - memmin + 2].int_ + s > d)
	d = mem[p - memmin + 2].int_ + s;
      break;
      /*:653*/

    case 3:
    case 4:
    case 5:
      if (adjusttail != 0) {   /*655:*/
	while (mem[q - memmin].hh.rh != p)
	  q = mem[q - memmin].hh.rh;
	if (mem[p - memmin].hh.UU.U2.b0 == 5) {
	  mem[adjusttail - memmin].hh.rh = mem[p - memmin + 1].int_;
	  while (mem[adjusttail - memmin].hh.rh != 0)
	    adjusttail = mem[adjusttail - memmin].hh.rh;
	  p = mem[p - memmin].hh.rh;
	  freenode(mem[q - memmin].hh.rh, 2);
	} else {
	  mem[adjusttail - memmin].hh.rh = p;
	  adjusttail = p;
	  p = mem[p - memmin].hh.rh;
	}
	mem[q - memmin].hh.rh = p;
	p = q;
      }
      /*:655*/
      break;

    case 8:   /*1360:*/
      break;
      /*:1360*/

    case 10:   /*656:*/
      g = mem[p - memmin + 1].hh.UU.lh;
      x += mem[g - memmin + 1].int_;
      o = mem[g - memmin].hh.UU.U2.b0;
      totalstretch[o] += mem[g - memmin + 2].int_;
      o = mem[g - memmin].hh.UU.U2.b1;
      totalshrink[o] += mem[g - memmin + 3].int_;
      if (mem[p - memmin].hh.UU.U2.b1 >= 100) {
	g = mem[p - memmin + 1].hh.rh;
	if (mem[g - memmin + 3].int_ > h)
	  h = mem[g - memmin + 3].int_;
	if (mem[g - memmin + 2].int_ > d)
	  d = mem[g - memmin + 2].int_;
      }
      break;
      /*:656*/

    case 11:
    case 9:
      x += mem[p - memmin + 1].int_;
      break;

    case 6:   /*652:*/
      mem[29988 - memmin] = mem[p - memmin + 1];
      mem[29988 - memmin].hh.rh = mem[p - memmin].hh.rh;
      p = 29988;
      goto _L21;
      break;
      /*:652*/
    }
    p = mem[p - memmin].hh.rh;
  }  /*:651*/
  if (adjusttail != 0)
    mem[adjusttail - memmin].hh.rh = 0;
  mem[r - memmin + 3].int_ = h;
  mem[r - memmin + 2].int_ = d;   /*657:*/
  if (m == 1)
    w += x;
  mem[r - memmin + 1].int_ = w;
  x = w - x;
  if (x == 0) {
    mem[r - memmin + 5].hh.UU.U2.b0 = 0;
    mem[r - memmin + 5].hh.UU.U2.b1 = 0;
    mem[r - memmin + 6].gr = 0.0;
    goto _L10;
  } else if (x > 0) {   /*658:*/
    if (totalstretch[3] != 0)
      o = 3;
    else if (totalstretch[2] != 0)
      o = 2;
    else if (totalstretch[1] != 0)
      o = 1;
    else
      o = 0;   /*:659*/
    mem[r - memmin + 5].hh.UU.U2.b1 = o;
    mem[r - memmin + 5].hh.UU.U2.b0 = 1;
    if (totalstretch[o] != 0)
      mem[r - memmin + 6].gr = (double)x / totalstretch[o];
    else {
      mem[r - memmin + 5].hh.UU.U2.b0 = 0;
      mem[r - memmin + 6].gr = 0.0;
    }
    if (o == 0) {
      if (mem[r - memmin + 5].hh.rh != 0) {   /*660:*/
	lastbadness = badness(x, totalstretch[0]);
	if (lastbadness > eqtb[5288].int_) {
	  println();
	  if (lastbadness > 100)
	    printnl(844);
	  else
	    printnl(845);
	  print(846L);
	  printint(lastbadness);
	  goto _L50;
	}
      }
      /*:660*/
    }
    goto _L10;
  }
  /*659:*/
  /*:658*/
  else {
    if (totalshrink[3] != 0)
      o = 3;
    else if (totalshrink[2] != 0)
      o = 2;
    else if (totalshrink[1] != 0)
      o = 1;
    else
      o = 0;   /*:665*/
    mem[r - memmin + 5].hh.UU.U2.b1 = o;
    mem[r - memmin + 5].hh.UU.U2.b0 = 2;
    if (totalshrink[o] != 0)
      mem[r - memmin + 6].gr = (double)(-x) / totalshrink[o];
    else {
      mem[r - memmin + 5].hh.UU.U2.b0 = 0;
      mem[r - memmin + 6].gr = 0.0;
    }
    if (totalshrink[o] < -x && o == 0 && mem[r - memmin + 5].hh.rh != 0) {
      lastbadness = 1000000L;
      mem[r - memmin + 6].gr = 1.0;
      /*666:*/
      if (-x - totalshrink[0] > eqtb[5837].int_ || eqtb[5288].int_ < 100) {
	if (eqtb[5845].int_ > 0 && -x - totalshrink[0] > eqtb[5837].int_) {
	  while (mem[q - memmin].hh.rh != 0)
	    q = mem[q - memmin].hh.rh;
	  mem[q - memmin].hh.rh = newrule();
	  mem[mem[q - memmin].hh.rh - memmin + 1].int_ = eqtb[5845].int_;
	}
	println();
	printnl(852);
	printscaled(-x - totalshrink[0]);
	print(853L);
	goto _L50;
      }  /*:666*/
    } else if (o == 0) {
      if (mem[r - memmin + 5].hh.rh != 0) {   /*667:*/
	lastbadness = badness(-x, totalshrink[0]);
	if (lastbadness > eqtb[5288].int_) {
	  println();
	  printnl(854);
	  printint(lastbadness);
	  goto _L50;
	}
      }
      /*:667*/
    }
    goto _L10;
    /*664:*/
    /*665:*/
    /*:664*/
    /*:657*/
  }
_L50:   /*663:*/
  if (outputactive)
    print(847L);
  else {
    if (packbeginline != 0) {
      if (packbeginline > 0)
	print(848L);
      else
	print(849L);
      printint(labs(packbeginline));
      print(850L);
    } else
      print(851L);
    printint(line);
  }
  println();
  fontinshortdisplay = 0;
  shortdisplay((long)mem[r - memmin + 5].hh.rh);
  println();
  begindiagnostic();
  showbox(r);   /*:663*/
  enddiagnostic(true);
_L10:
  return r;
}


/*:649*/
/*668:*/
Static halfword vpackage(p, h, m, l)
halfword p;
scaled h;
smallnumber m;
scaled l;
{
  halfword r, g;
  scaled w = 0, d = 0, x = 0;
  scaled s;
  glueord o;

  lastbadness = 0;
  r = getnode(7L);
  mem[r - memmin].hh.UU.U2.b0 = 1;
  mem[r - memmin].hh.UU.U2.b1 = 0;
  mem[r - memmin + 4].int_ = 0;
  mem[r - memmin + 5].hh.rh = p;
  /*650:*/
  totalstretch[0] = 0;
  totalshrink[0] = 0;
  totalstretch[1] = 0;
  totalshrink[1] = 0;
  totalstretch[2] = 0;
  totalshrink[2] = 0;
  totalstretch[3] = 0;
  totalshrink[3] = 0;   /*:650*/
  while (p != 0) {   /*669:*/
    if (p >= himemmin)
      confusion(855);
    else {   /*670:*/
      switch (mem[p - memmin].hh.UU.U2.b0) {

      case 0:
      case 1:
      case 2:
      case 13:   /*:670*/
	x += d + mem[p - memmin + 3].int_;
	d = mem[p - memmin + 2].int_;
	if (mem[p - memmin].hh.UU.U2.b0 >= 2)
	  s = 0;
	else
	  s = mem[p - memmin + 4].int_;
	if (mem[p - memmin + 1].int_ + s > w)
	  w = mem[p - memmin + 1].int_ + s;
	break;

      case 8:   /*1359:*/
	break;
	/*:1359*/

      case 10:   /*671:*/
	x += d;
	d = 0;
	g = mem[p - memmin + 1].hh.UU.lh;
	x += mem[g - memmin + 1].int_;
	o = mem[g - memmin].hh.UU.U2.b0;
	totalstretch[o] += mem[g - memmin + 2].int_;
	o = mem[g - memmin].hh.UU.U2.b1;
	totalshrink[o] += mem[g - memmin + 3].int_;
	if (mem[p - memmin].hh.UU.U2.b1 >= 100) {
	  g = mem[p - memmin + 1].hh.rh;
	  if (mem[g - memmin + 1].int_ > w)
	    w = mem[g - memmin + 1].int_;
	}
	break;
	/*:671*/

      case 11:
	x += d + mem[p - memmin + 1].int_;
	d = 0;
	break;
      }
    }
    p = mem[p - memmin].hh.rh;
  }
  /*:669*/
  mem[r - memmin + 1].int_ = w;
  if (d > l) {
    x += d - l;
    mem[r - memmin + 2].int_ = l;
  } else
    mem[r - memmin + 2].int_ = d;
  /*672:*/
  if (m == 1)
    h += x;
  mem[r - memmin + 3].int_ = h;
  x = h - x;
  if (x == 0) {
    mem[r - memmin + 5].hh.UU.U2.b0 = 0;
    mem[r - memmin + 5].hh.UU.U2.b1 = 0;
    mem[r - memmin + 6].gr = 0.0;
    goto _L10;
  } else if (x > 0) {   /*673:*/
    if (totalstretch[3] != 0)
      o = 3;
    else if (totalstretch[2] != 0)
      o = 2;
    else if (totalstretch[1] != 0)
      o = 1;
    else
      o = 0;   /*:659*/
    mem[r - memmin + 5].hh.UU.U2.b1 = o;
    mem[r - memmin + 5].hh.UU.U2.b0 = 1;
    if (totalstretch[o] != 0)
      mem[r - memmin + 6].gr = (double)x / totalstretch[o];
    else {
      mem[r - memmin + 5].hh.UU.U2.b0 = 0;
      mem[r - memmin + 6].gr = 0.0;
    }
    if (o == 0) {
      if (mem[r - memmin + 5].hh.rh != 0) {   /*674:*/
	lastbadness = badness(x, totalstretch[0]);
	if (lastbadness > eqtb[5289].int_) {
	  println();
	  if (lastbadness > 100)
	    printnl(844);
	  else
	    printnl(845);
	  print(856L);
	  printint(lastbadness);
	  goto _L50;
	}
      }
      /*:674*/
    }
    goto _L10;
  }
  /*659:*/
  /*:673*/
  else {
    if (totalshrink[3] != 0)
      o = 3;
    else if (totalshrink[2] != 0)
      o = 2;
    else if (totalshrink[1] != 0)
      o = 1;
    else
      o = 0;   /*:665*/
    mem[r - memmin + 5].hh.UU.U2.b1 = o;
    mem[r - memmin + 5].hh.UU.U2.b0 = 2;
    if (totalshrink[o] != 0)
      mem[r - memmin + 6].gr = (double)(-x) / totalshrink[o];
    else {
      mem[r - memmin + 5].hh.UU.U2.b0 = 0;
      mem[r - memmin + 6].gr = 0.0;
    }
    if (totalshrink[o] < -x && o == 0 && mem[r - memmin + 5].hh.rh != 0) {
      lastbadness = 1000000L;
      mem[r - memmin + 6].gr = 1.0;
      /*677:*/
      if (-x - totalshrink[0] > eqtb[5838].int_ || eqtb[5289].int_ < 100) {
	println();
	printnl(857);
	printscaled(-x - totalshrink[0]);
	print(858L);
	goto _L50;
      }  /*:677*/
    } else if (o == 0) {
      if (mem[r - memmin + 5].hh.rh != 0) {   /*678:*/
	lastbadness = badness(-x, totalshrink[0]);
	if (lastbadness > eqtb[5289].int_) {
	  println();
	  printnl(859);
	  printint(lastbadness);
	  goto _L50;
	}
      }
      /*:678*/
    }
    goto _L10;
    /*676:*/
    /*665:*/
    /*:676*/
    /*:672*/
  }
_L50:   /*675:*/
  if (outputactive)
    print(847L);
  else {
    if (packbeginline != 0) {
      print(849L);
      printint(labs(packbeginline));
      print(850L);
    } else
      print(851L);
    printint(line);
    println();
  }
  begindiagnostic();
  showbox(r);   /*:675*/
  enddiagnostic(true);
_L10:
  return r;
}


/*:668*/
/*679:*/
Static Void appendtovlist(b)
halfword b;
{
  scaled d;
  halfword p;

  if (curlist.auxfield.int_ > -65536000L) {
    d = mem[eqtb[2882].hh.rh - memmin + 1].int_ - curlist.auxfield.int_ -
	mem[b - memmin + 3].int_;
    if (d < eqtb[5831].int_)
      p = newparamglue(0);
    else {
      p = newskipparam(1);
      mem[tempptr - memmin + 1].int_ = d;
    }
    mem[curlist.tailfield - memmin].hh.rh = p;
    curlist.tailfield = p;
  }
  mem[curlist.tailfield - memmin].hh.rh = b;
  curlist.tailfield = b;
  curlist.auxfield.int_ = mem[b - memmin + 2].int_;
}


/*:679*/
/*686:*/
Static halfword newnoad()
{
  halfword p;

  p = getnode(4L);
  mem[p - memmin].hh.UU.U2.b0 = 16;
  mem[p - memmin].hh.UU.U2.b1 = 0;
  mem[p - memmin + 1].hh = emptyfield;
  mem[p - memmin + 3].hh = emptyfield;
  mem[p - memmin + 2].hh = emptyfield;
  return p;
}


/*:686*/
/*688:*/
Static halfword newstyle(s)
smallnumber s;
{
  halfword p;

  p = getnode(3L);
  mem[p - memmin].hh.UU.U2.b0 = 14;
  mem[p - memmin].hh.UU.U2.b1 = s;
  mem[p - memmin + 1].int_ = 0;
  mem[p - memmin + 2].int_ = 0;
  return p;
}


/*:688*/
/*689:*/
Static halfword newchoice()
{
  halfword p;

  p = getnode(3L);
  mem[p - memmin].hh.UU.U2.b0 = 15;
  mem[p - memmin].hh.UU.U2.b1 = 0;
  mem[p - memmin + 1].hh.UU.lh = 0;
  mem[p - memmin + 1].hh.rh = 0;
  mem[p - memmin + 2].hh.UU.lh = 0;
  mem[p - memmin + 2].hh.rh = 0;
  return p;
}


/*:689*/
/*693:*/
Static Void showinfo()
{
  shownodelist((long)mem[tempptr - memmin].hh.UU.lh);
}


/*:693*/
/*704:*/
Static halfword fractionrule(t)
scaled t;
{
  halfword p;

  p = newrule();
  mem[p - memmin + 3].int_ = t;
  mem[p - memmin + 2].int_ = 0;
  return p;
}


/*:704*/
/*705:*/
Static halfword overbar(b, k, t)
halfword b;
scaled k, t;
{
  halfword p, q;

  p = newkern(k);
  mem[p - memmin].hh.rh = b;
  q = fractionrule(t);
  mem[q - memmin].hh.rh = p;
  p = newkern(t);
  mem[p - memmin].hh.rh = q;
  return (vpackage(p, 0L, 1, 1073741823L));
}


/*:705*/
/*706:*/
/*709:*/
Static halfword charbox(f, c)
internalfontnumber f;
quarterword c;
{
  fourquarters q;
  eightbits hd;
  halfword b, p;

  q = fontinfo[charbase[f] + c].qqqq;
  hd = q.b1;
  b = newnullbox();
  mem[b - memmin + 1].int_ = fontinfo[widthbase[f] + q.b0].int_ +
			     fontinfo[italicbase[f] + q.b2 / 4].int_;
  mem[b - memmin + 3].int_ = fontinfo[heightbase[f] + hd / 16].int_;
  mem[b - memmin + 2].int_ = fontinfo[depthbase[f] + (hd & 15)].int_;
  p = getavail();
  mem[p - memmin].hh.UU.U2.b1 = c;
  mem[p - memmin].hh.UU.U2.b0 = f;
  mem[b - memmin + 5].hh.rh = p;
  return b;
}


/*:709*/
/*711:*/
Static Void stackintobox(b, f, c)
halfword b;
internalfontnumber f;
quarterword c;
{
  halfword p;

  p = charbox(f, c);
  mem[p - memmin].hh.rh = mem[b - memmin + 5].hh.rh;
  mem[b - memmin + 5].hh.rh = p;
  mem[b - memmin + 3].int_ = mem[p - memmin + 3].int_;
}


/*:711*/
/*712:*/
Static scaled heightplusdepth(f, c)
internalfontnumber f;
quarterword c;
{
  fourquarters q;
  eightbits hd;

  q = fontinfo[charbase[f] + c].qqqq;
  hd = q.b1;
  return (fontinfo[heightbase[f] + hd / 16].int_ +
	  fontinfo[depthbase[f] + (hd & 15)].int_);
}


/*:712*/
Static halfword vardelimiter(d, s, v)
halfword d;
smallnumber s;
scaled v;
{
  halfword b;
  internalfontnumber f = 0;
  internalfontnumber g;
  quarterword c, x, y;
  long m, n;
  scaled u;
  scaled w = 0;
  fourquarters q;
  eightbits hd;
  fourquarters r;
  smallnumber z;
  boolean largeattempt = false;

  z = mem[d - memmin].qqqq.b0;
  x = mem[d - memmin].qqqq.b1;
  while (true) {   /*707:*/
    if (z != 0 || x != 0) {   /*:707*/
      z += s + 16;
      do {
	z -= 16;
	g = eqtb[z+3934].hh.rh;
	if (g != 0) {   /*708:*/
	  y = x;
	  if (y >= fontbc[g] && y <= fontec[g]) {
_L22:
	    q = fontinfo[charbase[g] + y].qqqq;
	    if (q.b0 > 0) {
	      if ((q.b2 & 3) == 3) {
		f = g;
		c = y;
		goto _L40;
	      }
	      hd = q.b1;
	      u = fontinfo[heightbase[g] + hd / 16].int_ +
		  fontinfo[depthbase[g] + (hd & 15)].int_;
	      if (u > w) {
		f = g;
		c = y;
		w = u;
		if (u >= v)
		  goto _L40;
	      }
	      if ((q.b2 & 3) == 2) {
		y = q.b3;
		goto _L22;
	      }
	    }
	  }
	}  /*:708*/
      } while (z >= 16);
    }
    if (largeattempt)
      goto _L40;
    largeattempt = true;
    z = mem[d - memmin].qqqq.b2;
    x = mem[d - memmin].qqqq.b3;
  }
_L40:
  if (f != 0) {   /*710:*/
    if ((q.b2 & 3) == 3) {   /*713:*/
      b = newnullbox();
      mem[b - memmin].hh.UU.U2.b0 = 1;
      r = fontinfo[extenbase[f] + q.b3].qqqq;   /*714:*/
      c = r.b3;
      u = heightplusdepth(f, c);
      w = 0;
      q = fontinfo[charbase[f] + c].qqqq;
      mem[b - memmin + 1].int_ = fontinfo[widthbase[f] + q.b0].int_ +
				 fontinfo[italicbase[f] + q.b2 / 4].int_;
      c = r.b2;
      if (c != 0)
	w += heightplusdepth(f, c);
      c = r.b1;
      if (c != 0)
	w += heightplusdepth(f, c);
      c = r.b0;
      if (c != 0)
	w += heightplusdepth(f, c);
      n = 0;
      if (u > 0) {
	while (w < v) {   /*:714*/
	  w += u;
	  n++;
	  if (r.b1 != 0)
	    w += u;
	}
      }
      c = r.b2;
      if (c != 0)
	stackintobox(b, f, c);
      c = r.b3;
      for (m = 1; m <= n; m++)
	stackintobox(b, f, c);
      c = r.b1;
      if (c != 0) {
	stackintobox(b, f, c);
	c = r.b3;
	for (m = 1; m <= n; m++)
	  stackintobox(b, f, c);
      }
      c = r.b0;
      if (c != 0)
	stackintobox(b, f, c);
      mem[b - memmin + 2].int_ = w - mem[b - memmin + 3].int_;
    }
    /*:713*/
    else
      b = charbox(f, c);   /*:710*/
  } else {
    b = newnullbox();
    mem[b - memmin + 1].int_ = eqtb[5840].int_;
  }
  mem[b - memmin + 4].int_ =
    half(mem[b - memmin + 3].int_ - mem[b - memmin + 2].int_) -
    fontinfo[parambase[eqtb[s+3936].hh.rh] + 22].int_;
  return b;
}


/*:706*/
/*715:*/
Static halfword rebox(b, w)
halfword b;
scaled w;
{
  halfword p;
  internalfontnumber f;
  scaled v;

  if (mem[b - memmin + 1].int_ != w && mem[b - memmin + 5].hh.rh != 0) {
    if (mem[b - memmin].hh.UU.U2.b0 == 1)
      b = hpack(b, 0L, 1);
    p = mem[b - memmin + 5].hh.rh;
    if (p >= himemmin && mem[p - memmin].hh.rh == 0) {
      f = mem[p - memmin].hh.UU.U2.b0;
      v = fontinfo[widthbase[f] +
		   fontinfo[charbase[f] + mem[p - memmin].hh.UU.U2.b1].qqqq.b0].int_;
      if (v != mem[b - memmin + 1].int_)
	mem[p - memmin].hh.rh = newkern(mem[b - memmin + 1].int_ - v);
    }
    freenode(b, 7);
    b = newglue(12);
    mem[b - memmin].hh.rh = p;
    while (mem[p - memmin].hh.rh != 0)
      p = mem[p - memmin].hh.rh;
    mem[p - memmin].hh.rh = newglue(12);
    return (hpack(b, w, 0));
  } else {
    mem[b - memmin + 1].int_ = w;
    return b;
  }
}


/*:715*/
/*716:*/
Static halfword mathglue(g, m)
halfword g;
scaled m;
{
  halfword p;
  long n;
  scaled f;

  n = xovern(m, 65536L);
  f = tex_remainder;
  if (f < 0) {
    n--;
    f += 65536L;
  }
  p = getnode(4L);
  mem[p - memmin + 1].int_ = multandadd(n, mem[g - memmin + 1].int_,
      xnoverd(mem[g - memmin + 1].int_, f, 65536L), 1073741823L);
  mem[p - memmin].hh.UU.U2.b0 = mem[g - memmin].hh.UU.U2.b0;
  if (mem[p - memmin].hh.UU.U2.b0 == 0)
    mem[p - memmin + 2].int_ = multandadd(n, mem[g - memmin + 2].int_,
	xnoverd(mem[g - memmin + 2].int_, f, 65536L), 1073741823L);
  else
    mem[p - memmin + 2].int_ = mem[g - memmin + 2].int_;
  mem[p - memmin].hh.UU.U2.b1 = mem[g - memmin].hh.UU.U2.b1;
  if (mem[p - memmin].hh.UU.U2.b1 == 0)
    mem[p - memmin + 3].int_ = multandadd(n, mem[g - memmin + 3].int_,
	xnoverd(mem[g - memmin + 3].int_, f, 65536L), 1073741823L);
  else
    mem[p - memmin + 3].int_ = mem[g - memmin + 3].int_;
  return p;
}


/*:716*/
/*717:*/
Static Void mathkern(p, m)
halfword p;
scaled m;
{
  long n;
  scaled f;

  if (mem[p - memmin].hh.UU.U2.b1 != 99)
    return;
  n = xovern(m, 65536L);
  f = tex_remainder;
  if (f < 0) {
    n--;
    f += 65536L;
  }
  mem[p - memmin + 1].int_ = multandadd(n, mem[p - memmin + 1].int_,
      xnoverd(mem[p - memmin + 1].int_, f, 65536L), 1073741823L);
  mem[p - memmin].hh.UU.U2.b1 = 1;
}


/*:717*/
/*718:*/
Static Void flushmath()
{
  flushnodelist(mem[curlist.headfield - memmin].hh.rh);
  flushnodelist((int)curlist.auxfield.int_);
  mem[curlist.headfield - memmin].hh.rh = 0;
  curlist.tailfield = curlist.headfield;
  curlist.auxfield.int_ = 0;
}


/*:718*/
/*720:*/
Static Void mlisttohlist PV();


Static halfword cleanbox(p, s)
halfword p;
smallnumber s;
{
  halfword q;
  smallnumber savestyle;
  halfword x, r;

  switch (mem[p - memmin].hh.rh) {

  case 1:
    curmlist = newnoad();
    mem[curmlist - memmin + 1] = mem[p - memmin];
    break;

  case 2:
    q = mem[p - memmin].hh.UU.lh;
    goto _L40;
    break;

  case 3:
    curmlist = mem[p - memmin].hh.UU.lh;
    break;

  default:
    q = newnullbox();
    goto _L40;
    break;
  }
  savestyle = curstyle;
  curstyle = s;
  mlistpenalties = false;
  mlisttohlist();
  q = mem[29997 - memmin].hh.rh;
  curstyle = savestyle;
  /*703:*/
  if (curstyle < 4)
    cursize = 0;
  else
    cursize = (curstyle - 2) / 2 * 16;
  curmu = xovern(fontinfo[parambase[eqtb[cursize+3936].hh.rh] + 6].int_, 18L);
      /*:703*/
_L40:
  if (q >= himemmin || q == 0)
    x = hpack(q, 0L, 1);
  else if (mem[q - memmin].hh.rh == 0 && mem[q - memmin].hh.UU.U2.b0 <= 1 &&
	   mem[q - memmin + 4].int_ == 0)
    x = q;
  else
    x = hpack(q, 0L, 1);
  /*721:*/
  q = mem[x - memmin + 5].hh.rh;
  if (q < himemmin) {
    return x;
  }  /*:721*/
  r = mem[q - memmin].hh.rh;
  if (r == 0)
    return x;
  if (mem[r - memmin].hh.rh != 0)
    return x;
  if (r >= himemmin)
    return x;
  if (mem[r - memmin].hh.UU.U2.b0 == 11) {
    freenode(r, 2);
    mem[q - memmin].hh.rh = 0;
  }
  return x;
}


/*:720*/
/*722:*/
Static Void fetch(a)
halfword a;
{
  curc = mem[a - memmin].hh.UU.U2.b1;
  curf = eqtb[mem[a - memmin].hh.UU.U2.b0 + cursize + 3934].hh.rh;
  if (curf == 0) {   /*723:*/
    printnl(262);
    print(338L);
    printsize((long)cursize);
    printchar(32);
    printint((long)mem[a - memmin].hh.UU.U2.b0);
    print(884L);
    print((long)curc);
    printchar(41);
    helpptr = 4;
    helpline[3] = 885;
    helpline[2] = 886;
    helpline[1] = 887;
    helpline[0] = 888;
    error();
    curi = nullcharacter;
    mem[a - memmin].hh.rh = 0;
    return;
  }
  /*:723*/
  if (curc >= fontbc[curf] && curc <= fontec[curf])
    curi = fontinfo[charbase[curf] + curc].qqqq;
  else
    curi = nullcharacter;
  if (curi.b0 > 0)
    return;
  charwarning(curf, curc);
  mem[a - memmin].hh.rh = 0;
  curi = nullcharacter;
}


/*:722*/
/*726:*/
/*734:*/
Static Void makeover(q)
halfword q;
{
  mem[q - memmin + 1].hh.UU.lh = overbar(cleanbox(q + 1, curstyle / 2 * 2 + 1),
      fontinfo[parambase[eqtb[cursize+3937].hh.rh] + 8].int_ * 3,
      fontinfo[parambase[eqtb[cursize+3937].hh.rh] + 8].int_);
  mem[q - memmin + 1].hh.rh = 2;
}


/*:734*/
/*735:*/
Static Void makeunder(q)
halfword q;
{
  halfword p, x, y;
  scaled delta;

  x = cleanbox(q + 1, curstyle);
  p = newkern(fontinfo[parambase[eqtb[cursize+3937].hh.rh] + 8].int_ * 3);
  mem[x - memmin].hh.rh = p;
  mem[p - memmin].hh.rh = fractionrule(
      fontinfo[parambase[eqtb[cursize+3937].hh.rh] + 8].int_);
  y = vpackage(x, 0L, 1, 1073741823L);
  delta = mem[y - memmin + 3].int_ + mem[y - memmin + 2].int_ +
	  fontinfo[parambase[eqtb[cursize+3937].hh.rh] + 8].int_;
  mem[y - memmin + 3].int_ = mem[x - memmin + 3].int_;
  mem[y - memmin + 2].int_ = delta - mem[y - memmin + 3].int_;
  mem[q - memmin + 1].hh.UU.lh = y;
  mem[q - memmin + 1].hh.rh = 2;
}


/*:735*/
/*736:*/
Static Void makevcenter(q)
halfword q;
{
  halfword v;
  scaled delta;

  v = mem[q - memmin + 1].hh.UU.lh;
  if (mem[v - memmin].hh.UU.U2.b0 != 1)
    confusion(539);
  delta = mem[v - memmin + 3].int_ + mem[v - memmin + 2].int_;
  mem[v - memmin + 3].int_ =
    fontinfo[parambase[eqtb[cursize+3936].hh.rh] + 22].int_ + half(delta);
  mem[v - memmin + 2].int_ = delta - mem[v - memmin + 3].int_;
}


/*:736*/
/*737:*/
Static Void makeradical(q)
halfword q;
{
  halfword x, y;
  scaled delta, clr;

  x = cleanbox(q + 1, curstyle / 2 * 2 + 1);
  if (curstyle < 2)
    clr = fontinfo[parambase[eqtb[cursize+3937].hh.rh] + 8].int_ +
	  labs(fontinfo[parambase[eqtb[cursize+3936].hh.rh] + 5].int_) / 4;
  else {
    clr = fontinfo[parambase[eqtb[cursize+3937].hh.rh] + 8].int_;
    clr += labs(clr) / 4;
  }
  y = vardelimiter(q + 4, cursize,
		   mem[x - memmin + 3].int_ + mem[x - memmin + 2].int_ + clr +
		   fontinfo[parambase[eqtb[cursize+3937].hh.rh] + 8].int_);
  delta = mem[y - memmin + 2].int_ - mem[x - memmin + 3].int_ -
	  mem[x - memmin + 2].int_ - clr;
  if (delta > 0)
    clr += half(delta);
  mem[y - memmin + 4].int_ = -(mem[x - memmin + 3].int_ + clr);
  mem[y - memmin].hh.rh = overbar(x, clr, mem[y - memmin + 3].int_);
  mem[q - memmin + 1].hh.UU.lh = hpack(y, 0L, 1);
  mem[q - memmin + 1].hh.rh = 2;
}


/*:737*/
/*738:*/
Static Void makemathaccent(q)
halfword q;
{
  halfword p, x, y;
  long a;
  quarterword c;
  internalfontnumber f;
  fourquarters i;
  scaled s = 0;
  scaled h, delta, w;

  fetch(q + 4);
  if (curi.b0 <= 0)
    return;
  i = curi;
  c = curc;
  f = curf;   /*741:*/
  if (mem[q - memmin + 1].hh.rh == 1) {
    fetch(q + 1);
    if ((curi.b2 & 3) == 1) {
      a = ligkernbase[curf] + curi.b3;
      curi = fontinfo[a].qqqq;
      if (curi.b0 > 128) {
	a = ligkernbase[curf] + curi.b2 * 256 + curi.b3;
	curi = fontinfo[a].qqqq;
      }
      while (true) {
	if (curi.b1 == skewchar[curf]) {
	  if (curi.b2 >= 128) {
	    if (curi.b0 <= 128)
	      s = fontinfo[kernbase[curf] + curi.b2 * 256 + curi.b3].int_;
	  }
	  goto _L31;
	}
	if (curi.b0 >= 128)
	  goto _L31;
	a += curi.b0 + 1;
	curi = fontinfo[a].qqqq;
      }
    }
  }
_L31:   /*:741*/
  x = cleanbox(q + 1, curstyle / 2 * 2 + 1);
  w = mem[x - memmin + 1].int_;
  h = mem[x - memmin + 3].int_;
  /*740:*/
  while (true) {
    if ((i.b2 & 3) != 2)
      goto _L30;
    y = i.b3;
    i = fontinfo[charbase[f] + y].qqqq;
    if (i.b0 <= 0)
      goto _L30;
    if (fontinfo[widthbase[f] + i.b0].int_ > w)
      goto _L30;
    c = y;
  }
_L30:   /*:740*/
  if (h < fontinfo[parambase[f] + 5].int_)
    delta = h;
  else
    delta = fontinfo[parambase[f] + 5].int_;
  if (mem[q - memmin + 2].hh.rh != 0 || mem[q - memmin + 3].hh.rh != 0) {
    if (mem[q - memmin + 1].hh.rh == 1) {   /*:742*/
      /*742:*/
      flushnodelist(x);
      x = newnoad();
      mem[x - memmin + 1] = mem[q - memmin + 1];
      mem[x - memmin + 2] = mem[q - memmin + 2];
      mem[x - memmin + 3] = mem[q - memmin + 3];
      mem[q - memmin + 2].hh = emptyfield;
      mem[q - memmin + 3].hh = emptyfield;
      mem[q - memmin + 1].hh.rh = 3;
      mem[q - memmin + 1].hh.UU.lh = x;
      x = cleanbox(q + 1, curstyle);
      delta += mem[x - memmin + 3].int_ - h;
      h = mem[x - memmin + 3].int_;
    }
  }
  y = charbox(f, c);
  mem[y - memmin + 4].int_ = s + half(w - mem[y - memmin + 1].int_);
  mem[y - memmin + 1].int_ = 0;
  p = newkern(-delta);
  mem[p - memmin].hh.rh = x;
  mem[y - memmin].hh.rh = p;
  y = vpackage(y, 0L, 1, 1073741823L);
  mem[y - memmin + 1].int_ = mem[x - memmin + 1].int_;
  if (mem[y - memmin + 3].int_ < h) {   /*739:*/
    p = newkern(h - mem[y - memmin + 3].int_);
    mem[p - memmin].hh.rh = mem[y - memmin + 5].hh.rh;
    mem[y - memmin + 5].hh.rh = p;
    mem[y - memmin + 3].int_ = h;
  }
  /*:739*/
  mem[q - memmin + 1].hh.UU.lh = y;
  mem[q - memmin + 1].hh.rh = 2;
}


/*:738*/
/*743:*/
Static Void makefraction(q)
halfword q;
{
  halfword p, v, x, y, z;
  scaled delta, delta1, delta2, shiftup, shiftdown, clr;

  if (mem[q - memmin + 1].int_ == 1073741824L)
    mem[q - memmin + 1].int_ =
      fontinfo[parambase[eqtb[cursize+3937].hh.rh] + 8].int_;
  /*744:*/
  x = cleanbox(q + 2, curstyle - curstyle / 6 * 2 + 2);
  z = cleanbox(q + 3, curstyle / 2 * 2 - curstyle / 6 * 2 + 3);
  if (mem[x - memmin + 1].int_ < mem[z - memmin + 1].int_)
    x = rebox(x, mem[z - memmin + 1].int_);
  else
    z = rebox(z, mem[x - memmin + 1].int_);
  if (curstyle < 2) {
    shiftup = fontinfo[parambase[eqtb[cursize+3936].hh.rh] + 8].int_;
    shiftdown = fontinfo[parambase[eqtb[cursize+3936].hh.rh] + 11].int_;
  } else {
    shiftdown = fontinfo[parambase[eqtb[cursize+3936].hh.rh] + 12].int_;
    if (mem[q - memmin + 1].int_ != 0)
      shiftup = fontinfo[parambase[eqtb[cursize+3936].hh.rh] + 9].int_;
    else
      shiftup = fontinfo[parambase[eqtb[cursize+3936].hh.rh] + 10].int_;
  }
  /*:744*/
  if (mem[q - memmin + 1].int_ == 0) {   /*745:*/
    if (curstyle < 2)
      clr = fontinfo[parambase[eqtb[cursize+3937].hh.rh] + 8].int_ * 7;
    else
      clr = fontinfo[parambase[eqtb[cursize+3937].hh.rh] + 8].int_ * 3;
    delta = half(clr - shiftup + mem[x - memmin + 2].int_ +
		 mem[z - memmin + 3].int_ - shiftdown);
    if (delta > 0) {
      shiftup += delta;
      shiftdown += delta;
    }
  }
  /*:745*/
  else {
    if (curstyle < 2)
      clr = mem[q - memmin + 1].int_ * 3;
    else
      clr = mem[q - memmin + 1].int_;
    delta = half(mem[q - memmin + 1].int_);
    delta1 = clr - shiftup + mem[x - memmin + 2].int_ +
	     fontinfo[parambase[eqtb[cursize+3936].hh.rh] + 22].int_ + delta;
    delta2 = clr - fontinfo[parambase[eqtb[cursize+3936].hh.rh] + 22].int_ +
	     delta + mem[z - memmin + 3].int_ - shiftdown;
    if (delta1 > 0)
      shiftup += delta1;
    if (delta2 > 0)
      shiftdown += delta2;
  }
  /*746:*/
  /*:746*/
  /*747:*/
  v = newnullbox();
  mem[v - memmin].hh.UU.U2.b0 = 1;
  mem[v - memmin + 3].int_ = shiftup + mem[x - memmin + 3].int_;
  mem[v - memmin + 2].int_ = mem[z - memmin + 2].int_ + shiftdown;
  mem[v - memmin + 1].int_ = mem[x - memmin + 1].int_;
  if (mem[q - memmin + 1].int_ == 0) {
    p = newkern(shiftup - mem[x - memmin + 2].int_ -
		mem[z - memmin + 3].int_ + shiftdown);
    mem[p - memmin].hh.rh = z;
  } else {
    y = fractionrule(mem[q - memmin + 1].int_);
    p = newkern(fontinfo[parambase[eqtb[cursize+3936].hh.rh] + 22].int_ -
		delta - mem[z - memmin + 3].int_ + shiftdown);
    mem[y - memmin].hh.rh = p;
    mem[p - memmin].hh.rh = z;
    p = newkern(shiftup - mem[x - memmin + 2].int_ -
		fontinfo[parambase[eqtb[cursize+3936].hh.rh] + 22].int_ - delta);
    mem[p - memmin].hh.rh = y;
  }
  mem[x - memmin].hh.rh = p;
  mem[v - memmin + 5].hh.rh = x;   /*:747*/
  /*748:*/
  if (curstyle < 2)
    delta = fontinfo[parambase[eqtb[cursize+3936].hh.rh] + 20].int_;
  else
    delta = fontinfo[parambase[eqtb[cursize+3936].hh.rh] + 21].int_;
  x = vardelimiter(q + 4, cursize, delta);
  mem[x - memmin].hh.rh = v;
  z = vardelimiter(q + 5, cursize, delta);
  mem[v - memmin].hh.rh = z;
  mem[q - memmin + 1].int_ = hpack(x, 0L, 1);   /*:748*/
}


/*:743*/
/*749:*/
Static scaled makeop(q)
halfword q;
{
  scaled delta, shiftup, shiftdown;
  halfword p, v, x, y, z;
  quarterword c;
  fourquarters i;

  if (mem[q - memmin].hh.UU.U2.b1 == 0 && curstyle < 2)
    mem[q - memmin].hh.UU.U2.b1 = 1;
  if (mem[q - memmin + 1].hh.rh == 1) {
    fetch(q + 1);
    if (curstyle < 2 && (curi.b2 & 3) == 2) {
      c = curi.b3;
      i = fontinfo[charbase[curf] + c].qqqq;
      if (i.b0 > 0) {
	curc = c;
	curi = i;
	mem[q - memmin + 1].hh.UU.U2.b1 = c;
      }
    }
    delta = fontinfo[italicbase[curf] + curi.b2 / 4].int_;
    x = cleanbox(q + 1, curstyle);
    if (mem[q - memmin + 3].hh.rh != 0 && mem[q - memmin].hh.UU.U2.b1 != 1)
      mem[x - memmin + 1].int_ -= delta;
    mem[x - memmin + 4].int_ =
      half(mem[x - memmin + 3].int_ - mem[x - memmin + 2].int_) -
      fontinfo[parambase[eqtb[cursize+3936].hh.rh] + 22].int_;
    mem[q - memmin + 1].hh.rh = 2;
    mem[q - memmin + 1].hh.UU.lh = x;
  } else
    delta = 0;
  if (mem[q - memmin].hh.UU.U2.b1 != 1)   /*750:*/
    return delta;
  /*:750*/
  x = cleanbox(q + 2, curstyle / 4 * 2 + (curstyle & 1) + 4);
  y = cleanbox(q + 1, curstyle);
  z = cleanbox(q + 3, curstyle / 4 * 2 + 5);
  v = newnullbox();
  mem[v - memmin].hh.UU.U2.b0 = 1;
  mem[v - memmin + 1].int_ = mem[y - memmin + 1].int_;
  if (mem[x - memmin + 1].int_ > mem[v - memmin + 1].int_)
    mem[v - memmin + 1].int_ = mem[x - memmin + 1].int_;
  if (mem[z - memmin + 1].int_ > mem[v - memmin + 1].int_)
    mem[v - memmin + 1].int_ = mem[z - memmin + 1].int_;
  x = rebox(x, mem[v - memmin + 1].int_);
  y = rebox(y, mem[v - memmin + 1].int_);
  z = rebox(z, mem[v - memmin + 1].int_);
  mem[x - memmin + 4].int_ = half(delta);
  mem[z - memmin + 4].int_ = -mem[x - memmin + 4].int_;
  mem[v - memmin + 3].int_ = mem[y - memmin + 3].int_;
  mem[v - memmin + 2].int_ = mem[y - memmin + 2].int_;
  /*751:*/
  if (mem[q - memmin + 2].hh.rh == 0) {
    freenode(x, 7);
    mem[v - memmin + 5].hh.rh = y;
  } else {
    shiftup = fontinfo[parambase[eqtb[cursize+3937].hh.rh] + 11].int_ -
	      mem[x - memmin + 2].int_;
    if (shiftup < fontinfo[parambase[eqtb[cursize+3937].hh.rh] + 9].int_)
      shiftup = fontinfo[parambase[eqtb[cursize+3937].hh.rh] + 9].int_;
    p = newkern(shiftup);
    mem[p - memmin].hh.rh = y;
    mem[x - memmin].hh.rh = p;
    p = newkern(fontinfo[parambase[eqtb[cursize+3937].hh.rh] + 13].int_);
    mem[p - memmin].hh.rh = x;
    mem[v - memmin + 5].hh.rh = p;
    mem[v - memmin + 3].int_ +=
      fontinfo[parambase[eqtb[cursize+3937].hh.rh] + 13].int_ +
      mem[x - memmin + 3].int_ + mem[x - memmin + 2].int_ + shiftup;
  }
  if (mem[q - memmin + 3].hh.rh == 0)
    freenode(z, 7);
  else {
    shiftdown = fontinfo[parambase[eqtb[cursize+3937].hh.rh] + 12].int_ -
		mem[z - memmin + 3].int_;
    if (shiftdown < fontinfo[parambase[eqtb[cursize+3937].hh.rh] + 10].int_)
      shiftdown = fontinfo[parambase[eqtb[cursize+3937].hh.rh] + 10].int_;
    p = newkern(shiftdown);
    mem[y - memmin].hh.rh = p;
    mem[p - memmin].hh.rh = z;
    p = newkern(fontinfo[parambase[eqtb[cursize+3937].hh.rh] + 13].int_);
    mem[z - memmin].hh.rh = p;
    mem[v - memmin + 2].int_ +=
      fontinfo[parambase[eqtb[cursize+3937].hh.rh] + 13].int_ +
      mem[z - memmin + 3].int_ + mem[z - memmin + 2].int_ + shiftdown;
  }
  /*:751*/
  mem[q - memmin + 1].int_ = v;
  return delta;
}


/*:749*/
/*752:*/
Static Void makeord(q)
halfword q;
{
  long a;
  halfword p, r;

_L20:
  if (mem[q - memmin + 3].hh.rh == 0) {
    if (mem[q - memmin + 2].hh.rh == 0) {
      if (mem[q - memmin + 1].hh.rh == 1) {
	p = mem[q - memmin].hh.rh;
	if (p != 0) {
	  if (mem[p - memmin].hh.UU.U2.b0 >= 16 &&
	      mem[p - memmin].hh.UU.U2.b0 <= 22) {
	    if (mem[p - memmin + 1].hh.rh == 1) {
	      if (mem[p - memmin + 1].hh.UU.U2.b0 ==
		  mem[q - memmin + 1].hh.UU.U2.b0) {
		mem[q - memmin + 1].hh.rh = 4;
		fetch(q + 1);
		if ((curi.b2 & 3) == 1) {
		  a = ligkernbase[curf] + curi.b3;
		  curc = mem[p - memmin + 1].hh.UU.U2.b1;
		  curi = fontinfo[a].qqqq;
		  if (curi.b0 > 128) {
		    a = ligkernbase[curf] + curi.b2 * 256 + curi.b3;
		    curi = fontinfo[a].qqqq;
		  }
		  while (true) {   /*753:*/
		    if (curi.b1 == curc) {
		      if (curi.b0 <= 128) {
			if (curi.b2 >= 128) {
			  p = newkern(fontinfo[kernbase[curf] +
					       curi.b2 * 256 + curi.b3].int_);
			  mem[p - memmin].hh.rh = mem[q - memmin].hh.rh;
			  mem[q - memmin].hh.rh = p;
			  goto _L10;
			} else {
			  if (interrupt != 0)
			    pauseforinstructions();
			  switch (curi.b2) {

			  case 1:
			  case 5:
			    mem[q - memmin + 1].hh.UU.U2.b1 = curi.b3;
			    break;

			  case 2:
			  case 6:
			    mem[p - memmin + 1].hh.UU.U2.b1 = curi.b3;
			    break;

			  case 3:
			  case 7:
			  case 11:
			    r = newnoad();
			    mem[r - memmin + 1].hh.UU.U2.b1 = curi.b3;
			    mem[r - memmin + 1].hh.UU.U2.b0 =
			      mem[q - memmin + 1].hh.UU.U2.b0;
			    mem[q - memmin].hh.rh = r;
			    mem[r - memmin].hh.rh = p;
			    if (curi.b2 < 11)
			      mem[r - memmin + 1].hh.rh = 1;
			    else
			      mem[r - memmin + 1].hh.rh = 4;
			    break;

			  default:
			    mem[q - memmin].hh.rh = mem[p - memmin].hh.rh;
			    mem[q - memmin + 1].hh.UU.U2.b1 = curi.b3;
			    mem[q - memmin + 3] = mem[p - memmin + 3];
			    mem[q - memmin + 2] = mem[p - memmin + 2];
			    freenode(p, 4);
			    break;
			  }
			  if (curi.b2 > 3)
			    goto _L10;
			  mem[q - memmin + 1].hh.rh = 1;
			  goto _L20;
			}
		      }
		    }
		    /*:753*/
		    if (curi.b0 >= 128)
		      goto _L10;
		    a += curi.b0 + 1;
		    curi = fontinfo[a].qqqq;
		  }
		}
	      }
	    }
	  }
	}
      }
    }
  }
_L10: ;
}


/*:752*/
/*756:*/
Static Void makescripts(q, delta)
halfword q;
scaled delta;
{
  halfword p, x, y, z;
  scaled shiftup, shiftdown, clr;
  smallnumber t;

  p = mem[q - memmin + 1].int_;
  if (p >= himemmin) {
    shiftup = 0;
    shiftdown = 0;
  } else {
    z = hpack(p, 0L, 1);
    if (curstyle < 4)
      t = 16;
    else
      t = 32;
    shiftup = mem[z - memmin + 3].int_ -
	      fontinfo[parambase[eqtb[t+3936].hh.rh] + 18].int_;
    shiftdown = mem[z - memmin + 2].int_ +
		fontinfo[parambase[eqtb[t+3936].hh.rh] + 19].int_;
    freenode(z, 7);
  }
  if (mem[q - memmin + 2].hh.rh == 0) {   /*757:*/
    x = cleanbox(q + 3, curstyle / 4 * 2 + 5);
    mem[x - memmin + 1].int_ += eqtb[5841].int_;
    if (shiftdown < fontinfo[parambase[eqtb[cursize+3936].hh.rh] + 16].int_)
      shiftdown = fontinfo[parambase[eqtb[cursize+3936].hh.rh] + 16].int_;
    clr = mem[x - memmin + 3].int_ - labs(fontinfo[parambase[eqtb[cursize+3936].hh.rh] +
						   5].int_ * 4) / 5;
/* p2c: tex.p, line 3155: 
 * Note: Line breaker spent 0.0 seconds, 5000 tries on line 13090 [251] */
    if (shiftdown < clr)
      shiftdown = clr;
    mem[x - memmin + 4].int_ = shiftdown;
  }
  /*:757*/
  else {
    x = cleanbox(q + 2, curstyle / 4 * 2 + (curstyle & 1) + 4);
    mem[x - memmin + 1].int_ += eqtb[5841].int_;
    if (curstyle & 1)
      clr = fontinfo[parambase[eqtb[cursize+3936].hh.rh] + 15].int_;
    else if (curstyle < 2)
      clr = fontinfo[parambase[eqtb[cursize+3936].hh.rh] + 13].int_;
    else
      clr = fontinfo[parambase[eqtb[cursize+3936].hh.rh] + 14].int_;
    if (shiftup < clr)
      shiftup = clr;
    clr = mem[x - memmin + 2].int_ +
	  labs(fontinfo[parambase[eqtb[cursize+3936].hh.rh] + 5].int_) / 4;
    if (shiftup < clr)   /*:758*/
      shiftup = clr;
    if (mem[q - memmin + 3].hh.rh == 0)
      mem[x - memmin + 4].int_ = -shiftup;
    else {
      y = cleanbox(q + 3, curstyle / 4 * 2 + 5);
      mem[y - memmin + 1].int_ += eqtb[5841].int_;
      if (shiftdown < fontinfo[parambase[eqtb[cursize+3936].hh.rh] + 17].int_)
	shiftdown = fontinfo[parambase[eqtb[cursize+3936].hh.rh] + 17].int_;
      clr = fontinfo[parambase[eqtb[cursize+3937].hh.rh] + 8].int_ * 4 - shiftup +
	    mem[x - memmin + 2].int_ + mem[y - memmin + 3].int_ - shiftdown;
      if (clr > 0) {
	shiftdown += clr;
	clr = labs(fontinfo[parambase[eqtb[cursize+3936].hh.rh] + 5].int_ * 4) /
	      5 - shiftup + mem[x - memmin + 2].int_;
	if (clr > 0) {
	  shiftup += clr;
	  shiftdown -= clr;
	}
      }
      mem[x - memmin + 4].int_ = delta;
      p = newkern(shiftup - mem[x - memmin + 2].int_ -
		  mem[y - memmin + 3].int_ + shiftdown);
      mem[x - memmin].hh.rh = p;
      mem[p - memmin].hh.rh = y;
      x = vpackage(x, 0L, 1, 1073741823L);
      mem[x - memmin + 4].int_ = shiftdown;
      /*759:*/
      /*:759*/
    }
  }
  /*758:*/
  if (mem[q - memmin + 1].int_ == 0) {
    mem[q - memmin + 1].int_ = x;
    return;
  }
  p = mem[q - memmin + 1].int_;
  while (mem[p - memmin].hh.rh != 0)
    p = mem[p - memmin].hh.rh;
  mem[p - memmin].hh.rh = x;
}


/*:756*/
/*762:*/
Static smallnumber makeleftright(q, style, maxd, maxh)
halfword q;
smallnumber style;
scaled maxd, maxh;
{
  scaled delta, delta1, delta2;

  if (style < 4)
    cursize = 0;
  else
    cursize = (style - 2) / 2 * 16;
  delta2 = maxd + fontinfo[parambase[eqtb[cursize+3936].hh.rh] + 22].int_;
  delta1 = maxh + maxd - delta2;
  if (delta2 > delta1)
    delta1 = delta2;
  delta = delta1 / 500 * eqtb[5280].int_;
  delta2 = delta1 + delta1 - eqtb[5839].int_;
  if (delta < delta2)
    delta = delta2;
  mem[q - memmin + 1].int_ = vardelimiter(q + 1, cursize, delta);
  return (mem[q - memmin].hh.UU.U2.b0 - 10);
}


/*:762*/
Static Void mlisttohlist()
{
  halfword mlist;
  boolean penalties;
  smallnumber style, savestyle;
  halfword q;
  halfword r = 0;
  smallnumber rtype = 17;
  smallnumber t;
  halfword p, x, y, z;
  long pen;
  smallnumber s;
  scaled maxh = 0, maxd = 0;
  scaled delta;

  mlist = curmlist;
  penalties = mlistpenalties;
  style = curstyle;
  q = mlist;
  /*703:*/
  if (curstyle < 4)
    cursize = 0;
  else
    cursize = (curstyle - 2) / 2 * 16;
  curmu = xovern(fontinfo[parambase[eqtb[cursize+3936].hh.rh] + 6].int_, 18L);
      /*:703*/
  while (q != 0) {   /*727:*/
_L21:
    delta = 0;
    switch (mem[q - memmin].hh.UU.U2.b0) {

    case 18:
      switch (rtype) {

      case 18:
      case 17:
      case 19:
      case 20:
      case 22:
      case 30:
	mem[q - memmin].hh.UU.U2.b0 = 16;
	goto _L21;
	break;
      }
      break;

    case 19:
    case 21:
    case 22:
    case 31:   /*729:*/
      if (rtype == 18)
	mem[r - memmin].hh.UU.U2.b0 = 16;   /*:729*/
      if (mem[q - memmin].hh.UU.U2.b0 == 31)
	goto _L80;
      break;
      /*733:*/

    case 30:
      goto _L80;
      break;

    case 25:
      makefraction(q);
      goto _L82;
      break;

    case 17:
      delta = makeop(q);
      if (mem[q - memmin].hh.UU.U2.b1 == 1)
	goto _L82;
      break;

    case 16:
      makeord(q);
      break;

    case 20:
    case 23:
      /* blank case */
      break;

    case 24:
      makeradical(q);
      break;

    case 27:
      makeover(q);
      break;

    case 26:
      makeunder(q);
      break;

    case 28:
      makemathaccent(q);
      break;

    case 29:   /*:733*/
      makevcenter(q);
      break;
      /*730:*/

    case 14:
      curstyle = mem[q - memmin].hh.UU.U2.b1;
      /*703:*/
      if (curstyle < 4)
	cursize = 0;
      else
	cursize = (curstyle - 2) / 2 * 16;
      curmu = xovern(fontinfo[parambase[eqtb[cursize+3936].hh.rh] + 6].int_,
		     18L);
	  /*:703*/
      goto _L81;
      break;

    case 15:   /*731:*/
      switch (curstyle / 2) {

      case 0:
	p = mem[q - memmin + 1].hh.UU.lh;
	mem[q - memmin + 1].hh.UU.lh = 0;
	break;

      case 1:
	p = mem[q - memmin + 1].hh.rh;
	mem[q - memmin + 1].hh.rh = 0;
	break;

      case 2:
	p = mem[q - memmin + 2].hh.UU.lh;
	mem[q - memmin + 2].hh.UU.lh = 0;
	break;

      case 3:
	p = mem[q - memmin + 2].hh.rh;
	mem[q - memmin + 2].hh.rh = 0;
	break;
      }
      flushnodelist(mem[q - memmin + 1].hh.UU.lh);
      flushnodelist(mem[q - memmin + 1].hh.rh);
      flushnodelist(mem[q - memmin + 2].hh.UU.lh);
      flushnodelist(mem[q - memmin + 2].hh.rh);
      mem[q - memmin].hh.UU.U2.b0 = 14;
      mem[q - memmin].hh.UU.U2.b1 = curstyle;
      mem[q - memmin + 1].int_ = 0;
      mem[q - memmin + 2].int_ = 0;
      if (p != 0) {
	z = mem[q - memmin].hh.rh;
	mem[q - memmin].hh.rh = p;
	while (mem[p - memmin].hh.rh != 0)
	  p = mem[p - memmin].hh.rh;
	mem[p - memmin].hh.rh = z;
      }
      goto _L81;
      break;
      /*:731*/

    case 3:
    case 4:
    case 5:
    case 8:
    case 12:
    case 7:
      goto _L81;
      break;

    case 2:
      if (mem[q - memmin + 3].int_ > maxh)
	maxh = mem[q - memmin + 3].int_;
      if (mem[q - memmin + 2].int_ > maxd)
	maxd = mem[q - memmin + 2].int_;
      goto _L81;
      break;

    case 10:   /*732:*/
      if (mem[q - memmin].hh.UU.U2.b1 == 99) {
	x = mem[q - memmin + 1].hh.UU.lh;
	y = mathglue(x, curmu);
	deleteglueref(x);
	mem[q - memmin + 1].hh.UU.lh = y;
	mem[q - memmin].hh.UU.U2.b1 = 0;
      } else if (cursize != 0 && mem[q - memmin].hh.UU.U2.b1 == 98) {
	    /*:732*/
	      p = mem[q - memmin].hh.rh;
	if (p != 0) {
	  if (mem[p - memmin].hh.UU.U2.b0 == 10 ||
	      mem[p - memmin].hh.UU.U2.b0 == 11) {
	    mem[q - memmin].hh.rh = mem[p - memmin].hh.rh;
	    mem[p - memmin].hh.rh = 0;
	    flushnodelist(p);
	  }
	}
      }
      goto _L81;
      break;

    case 11:
      mathkern(q, curmu);
      goto _L81;
      break;

    /*:730*/
    default:
      confusion(889);
      break;
    }
    /*754:*/
    switch (mem[q - memmin + 1].hh.rh) {

    case 1:
    case 4:   /*:755*/
      /*755:*/
      fetch(q + 1);
      if (curi.b0 > 0) {
	delta = fontinfo[italicbase[curf] + curi.b2 / 4].int_;
	p = newcharacter(curf, curc);
	if (mem[q - memmin + 1].hh.rh == 4 &&
	    fontinfo[parambase[curf] + 2].int_ != 0)
	  delta = 0;
	if (mem[q - memmin + 3].hh.rh == 0 && delta != 0) {
	  mem[p - memmin].hh.rh = newkern(delta);
	  delta = 0;
	}
      } else
	p = 0;
      break;

    case 0:
      p = 0;
      break;

    case 2:
      p = mem[q - memmin + 1].hh.UU.lh;
      break;

    case 3:
      curmlist = mem[q - memmin + 1].hh.UU.lh;
      savestyle = curstyle;
      mlistpenalties = false;
      mlisttohlist();
      curstyle = savestyle;
      /*703:*/
      if (curstyle < 4)
	cursize = 0;
      else
	cursize = (curstyle - 2) / 2 * 16;
      curmu = xovern(fontinfo[parambase[eqtb[cursize+3936].hh.rh] + 6].int_,
		     18L);
	  /*:703*/
      p = hpack(mem[29997 - memmin].hh.rh, 0L, 1);
      break;

    default:
      confusion(890);
      break;
    }
    mem[q - memmin + 1].int_ = p;
    if (mem[q - memmin + 3].hh.rh == 0 && mem[q - memmin + 2].hh.rh == 0)
	  /*:754*/
	    goto _L82;
    /*:728*/
    makescripts(q, delta);
_L82:
    z = hpack((int)mem[q - memmin + 1].int_, 0L, 1);
    if (mem[z - memmin + 3].int_ > maxh)
      maxh = mem[z - memmin + 3].int_;
    if (mem[z - memmin + 2].int_ > maxd)
      maxd = mem[z - memmin + 2].int_;
    freenode(z, 7);
_L80:
    r = q;
    rtype = mem[r - memmin].hh.UU.U2.b0;
_L81:
    q = mem[q - memmin].hh.rh;
  }  /*:727*/
  /*728:*/
  /*729:*/
  if (rtype == 18) {
    mem[r - memmin].hh.UU.U2.b0 = 16;
    /*:729*/
  }
  /*760:*/
  p = 29997;
  mem[p - memmin].hh.rh = 0;
  q = mlist;
  rtype = 0;
  curstyle = style;
  /*703:*/
  if (curstyle < 4)
    cursize = 0;
  else
    cursize = (curstyle - 2) / 2 * 16;
  curmu = xovern(fontinfo[parambase[eqtb[cursize+3936].hh.rh] + 6].int_, 18L);
      /*:703*/
  while (q != 0) {   /*761:*/
    t = 16;
    s = 4;
    pen = 10000;
    switch (mem[q - memmin].hh.UU.U2.b0) {

    case 17:
    case 20:
    case 21:
    case 22:
    case 23:
      t = mem[q - memmin].hh.UU.U2.b0;
      break;

    case 18:
      t = 18;
      pen = eqtb[5271].int_;
      break;

    case 19:
      t = 19;
      pen = eqtb[5272].int_;
      break;

    case 16:
    case 29:
    case 27:
    case 26:
      /* blank case */
      break;

    case 24:
      s = 5;
      break;

    case 28:
      s = 5;
      break;

    case 25:
      s = 6;
      break;

    case 30:
    case 31:
      t = makeleftright(q, style, maxd, maxh);
      break;

    case 14:   /*763:*/
      curstyle = mem[q - memmin].hh.UU.U2.b1;
      s = 3;
      /*703:*/
      if (curstyle < 4)
	cursize = 0;
      else
	cursize = (curstyle - 2) / 2 * 16;
      curmu = xovern(fontinfo[parambase[eqtb[cursize+3936].hh.rh] + 6].int_,
		     18L);
	  /*:703*/
      goto _L83;
      break;
      /*:763*/

    case 8:
    case 12:
    case 2:
    case 7:
    case 5:
    case 3:
    case 4:
    case 10:
    case 11:
      mem[p - memmin].hh.rh = q;
      p = q;
      q = mem[q - memmin].hh.rh;
      mem[p - memmin].hh.rh = 0;
      goto _L30;
      break;

    default:
      confusion(891);
      break;
    }/*:761*/
    /*766:*/
    if (rtype > 0) {
      switch (strpool[rtype * 8 + t + magicoffset]) {

      case 48:
	x = 0;
	break;

      case 49:
	if (curstyle < 4)
	  x = 15;
	else
	  x = 0;
	break;

      case 50:
	x = 15;
	break;

      case 51:
	if (curstyle < 4)
	  x = 16;
	else
	  x = 0;
	break;

      case 52:
	if (curstyle < 4)
	  x = 17;
	else
	  x = 0;
	break;

      default:
	confusion(893);
	break;
      }
      if (x != 0) {
	y = mathglue(eqtb[x+2881].hh.rh, curmu);
	z = newglue(y);
	mem[y - memmin].hh.rh = 0;
	mem[p - memmin].hh.rh = z;
	p = z;
	mem[z - memmin].hh.UU.U2.b1 = x + 1;
      }
    }  /*:766*/
    /*767:*/
    if (mem[q - memmin + 1].int_ != 0) {
      mem[p - memmin].hh.rh = mem[q - memmin + 1].int_;
      do {
	p = mem[p - memmin].hh.rh;
      } while (mem[p - memmin].hh.rh != 0);
    }
    if (penalties) {
      if (mem[q - memmin].hh.rh != 0) {
	if (pen < 10000) {   /*:767*/
	  rtype = mem[mem[q - memmin].hh.rh - memmin].hh.UU.U2.b0;
	  if (rtype != 12) {
	    if (rtype != 19) {
	      z = newpenalty(pen);
	      mem[p - memmin].hh.rh = z;
	      p = z;
	    }
	  }
	}
      }
    }
    rtype = t;
_L83:
    r = q;
    q = mem[q - memmin].hh.rh;
    freenode(r, s);
_L30: ;
  }
  /*:760*/
}


/*:726*/
/*772:*/
Static Void pushalignment()
{
  halfword p;

  p = getnode(5L);
  mem[p - memmin].hh.rh = alignptr;
  mem[p - memmin].hh.UU.lh = curalign;
  mem[p - memmin + 1].hh.UU.lh = mem[29992 - memmin].hh.rh;
  mem[p - memmin + 1].hh.rh = curspan;
  mem[p - memmin + 2].int_ = curloop;
  mem[p - memmin + 3].int_ = alignstate;
  mem[p - memmin + 4].hh.UU.lh = curhead;
  mem[p - memmin + 4].hh.rh = curtail;
  alignptr = p;
  curhead = getavail();
}


Static Void popalignment()
{
  halfword p;

  mem[curhead - memmin].hh.rh = avail;
  avail = curhead;
  /*dynused:=dynused-1;*/
  p = alignptr;
  curtail = mem[p - memmin + 4].hh.rh;
  curhead = mem[p - memmin + 4].hh.UU.lh;
  alignstate = mem[p - memmin + 3].int_;
  curloop = mem[p - memmin + 2].int_;
  curspan = mem[p - memmin + 1].hh.rh;
  mem[29992 - memmin].hh.rh = mem[p - memmin + 1].hh.UU.lh;
  curalign = mem[p - memmin].hh.UU.lh;
  alignptr = mem[p - memmin].hh.rh;
  freenode(p, 5);
}


/*:772*/
/*774:*/
/*782:*/
Static Void getpreambletoken()
{
_L20:
  gettoken();
  while (curchr == 256 && curcmd == 4) {
    gettoken();
    if (curcmd > 100) {
      expand();
      gettoken();
    }
  }
  if (curcmd == 9)
    fatalerror(595);
  if (curcmd != 75 || curchr != 2893)
    return;
  scanoptionalequals();
  scanglue(2);
  if (eqtb[5305].int_ > 0)
    geqdefine(2893, 117, (int)curval);
  else
    eqdefine(2893, 117, (int)curval);
  goto _L20;
}


/*:782*/
Static Void alignpeek PV();

Static Void normalparagraph PV();


Static Void initalign()
{
  halfword savecsptr, p;

  savecsptr = curcs;
  pushalignment();
  alignstate = -1000000L;
  /*776:*/
  if (curlist.modefield == 203 &&
      (curlist.tailfield != curlist.headfield || curlist.auxfield.int_ != 0))
  {   /*:776*/
    printnl(262);
    print(680L);
    printesc(520);
    print(894L);
    helpptr = 3;
    helpline[2] = 895;
    helpline[1] = 896;
    helpline[0] = 897;
    error();
    flushmath();
  }
  pushnest();
  /*775:*/
  if (curlist.modefield == 203) {
    curlist.modefield = -1;
    curlist.auxfield.int_ = nest[nestptr-2].auxfield.int_;
  } else if (curlist.modefield > 0)
    curlist.modefield = -curlist.modefield;   /*:775*/
  scanspec(6, false);   /*777:*/
  mem[29992 - memmin].hh.rh = 0;
  curalign = 29992;
  curloop = 0;
  scannerstatus = 4;
  warningindex = savecsptr;
  alignstate = -1000000L;
  while (true) {   /*778:*/
    mem[curalign - memmin].hh.rh = newparamglue(11);
    curalign = mem[curalign - memmin].hh.rh;   /*:778*/
    if (curcmd == 5)
      goto _L30;
    /*779:*/
    /*783:*/
    p = 29996;
    mem[p - memmin].hh.rh = 0;
    while (true) {
      getpreambletoken();
      if (curcmd == 6)
	goto _L31;
      if (curcmd <= 5 && curcmd >= 4 && alignstate == -1000000L) {
	if (p == 29996 && curloop == 0 && curcmd == 4) {
	  curloop = curalign;
	  continue;
	} else {
	  printnl(262);
	  print(903L);
	  helpptr = 3;
	  helpline[2] = 904;
	  helpline[1] = 905;
	  helpline[0] = 906;
	  backerror();
	  goto _L31;
	}
      } else {
	if (curcmd != 10 || p != 29996) {
	  mem[p - memmin].hh.rh = getavail();
	  p = mem[p - memmin].hh.rh;
	  mem[p - memmin].hh.UU.lh = curtok;
	}
	continue;
      }
    }
_L31:   /*:783*/
    mem[curalign - memmin].hh.rh = newnullbox();
    curalign = mem[curalign - memmin].hh.rh;
    mem[curalign - memmin].hh.UU.lh = 29991;
    mem[curalign - memmin + 1].int_ = -1073741824L;
    mem[curalign - memmin + 3].int_ = mem[29996 - memmin].hh.rh;   /*784:*/
    p = 29996;
    mem[p - memmin].hh.rh = 0;
    while (true) {
_L22:
      getpreambletoken();
      if (curcmd <= 5 && curcmd >= 4 && alignstate == -1000000L)
	goto _L32;
      if (curcmd == 6) {
	printnl(262);
	print(907L);
	helpptr = 3;
	helpline[2] = 904;
	helpline[1] = 905;
	helpline[0] = 908;
	error();
	goto _L22;
      }
      mem[p - memmin].hh.rh = getavail();
      p = mem[p - memmin].hh.rh;
      mem[p - memmin].hh.UU.lh = curtok;
    }
_L32:
    mem[p - memmin].hh.rh = getavail();
    p = mem[p - memmin].hh.rh;
    mem[p - memmin].hh.UU.lh = 6714;   /*:784*/
    mem[curalign - memmin + 2].int_ = mem[29996 - memmin].hh.rh;   /*:779*/
  }
_L30:
  scannerstatus = 0;   /*:777*/
  newsavelevel(6);
  if (eqtb[3419].hh.rh != 0)
    begintokenlist(eqtb[3419].hh.rh, 13);
  alignpeek();
}


/*:774*/
/*786:*/
/*787:*/
Static Void initspan(p)
halfword p;
{
  pushnest();
  if (curlist.modefield == -102)
    curlist.auxfield.hh.UU.lh = 1000;
  else {
    curlist.auxfield.int_ = -65536000L;
    normalparagraph();
  }
  curspan = p;
}


/*:787*/
Static Void initrow()
{
  pushnest();
  curlist.modefield = -curlist.modefield - 103;
  if (curlist.modefield == -102)
    curlist.auxfield.hh.UU.lh = 0;
  else
    curlist.auxfield.int_ = 0;
  mem[curlist.tailfield - memmin].hh.rh = newglue(
      mem[mem[29992 - memmin].hh.rh - memmin + 1].hh.UU.lh);
  curlist.tailfield = mem[curlist.tailfield - memmin].hh.rh;
  mem[curlist.tailfield - memmin].hh.UU.U2.b1 = 12;
  curalign = mem[mem[29992 - memmin].hh.rh - memmin].hh.rh;
  curtail = curhead;
  initspan(curalign);
}


/*:786*/
/*788:*/
Static Void initcol()
{
  mem[curalign - memmin + 5].hh.UU.lh = curcmd;
  if (curcmd == 63)
    alignstate = 0;
  else {
    backinput();
    begintokenlist((int)mem[curalign - memmin + 3].int_, 1);
  }
}


/*:788*/
/*791:*/
Static boolean fincol()
{
  boolean Result;
  halfword p, q, r, s, u;
  scaled w;
  glueord o;
  halfword n;

  if (curalign == 0)
    confusion(909);
  q = mem[curalign - memmin].hh.rh;
  if (q == 0)
    confusion(909);
  if (alignstate < 500000L)
    fatalerror(595);
  p = mem[q - memmin].hh.rh;
  /*792:*/
  if (p == 0 && mem[curalign - memmin + 5].hh.UU.lh < 257) {
    if (curloop != 0) {   /*:793*/
      /*793:*/
      mem[q - memmin].hh.rh = newnullbox();
      p = mem[q - memmin].hh.rh;
      mem[p - memmin].hh.UU.lh = 29991;
      mem[p - memmin + 1].int_ = -1073741824L;
      curloop = mem[curloop - memmin].hh.rh;   /*794:*/
      q = 29996;
      r = mem[curloop - memmin + 3].int_;
      while (r != 0) {
	mem[q - memmin].hh.rh = getavail();
	q = mem[q - memmin].hh.rh;
	mem[q - memmin].hh.UU.lh = mem[r - memmin].hh.UU.lh;
	r = mem[r - memmin].hh.rh;
      }
      mem[q - memmin].hh.rh = 0;
      mem[p - memmin + 3].int_ = mem[29996 - memmin].hh.rh;
      q = 29996;
      r = mem[curloop - memmin + 2].int_;
      while (r != 0) {
	mem[q - memmin].hh.rh = getavail();
	q = mem[q - memmin].hh.rh;
	mem[q - memmin].hh.UU.lh = mem[r - memmin].hh.UU.lh;
	r = mem[r - memmin].hh.rh;
      }
      mem[q - memmin].hh.rh = 0;
      mem[p - memmin + 2].int_ = mem[29996 - memmin].hh.rh;   /*:794*/
      curloop = mem[curloop - memmin].hh.rh;
      mem[p - memmin].hh.rh = newglue(mem[curloop - memmin + 1].hh.UU.lh);
      mem[mem[p - memmin].hh.rh - memmin].hh.UU.U2.b1 = 12;
    } else {
      printnl(262);
      print(910L);
      printesc(899);
      helpptr = 3;
      helpline[2] = 911;
      helpline[1] = 912;
      helpline[0] = 913;
      mem[curalign - memmin + 5].hh.UU.lh = 257;
      error();
    }
  }
  /*:792*/
  if (mem[curalign - memmin + 5].hh.UU.lh != 256) {
    unsave();
    newsavelevel(6);
    /*796:*/
    if (curlist.modefield == -102) {
      adjusttail = curtail;
      u = hpack(mem[curlist.headfield - memmin].hh.rh, 0L, 1);
      w = mem[u - memmin + 1].int_;
      curtail = adjusttail;
      adjusttail = 0;
    } else {
      u = vpackage(mem[curlist.headfield - memmin].hh.rh, 0L, 1, 0L);
      w = mem[u - memmin + 3].int_;
    }
    n = 0;
    if (curspan != curalign) {   /*798:*/
      q = curspan;
      do {
	n++;
	q = mem[mem[q - memmin].hh.rh - memmin].hh.rh;
      } while (q != curalign);
      if (n > 255)
	confusion(914);
      q = curspan;
      while (mem[mem[q - memmin].hh.UU.lh - memmin].hh.rh < n)
	q = mem[q - memmin].hh.UU.lh;
      if (mem[mem[q - memmin].hh.UU.lh - memmin].hh.rh > n) {
	s = getnode(2L);
	mem[s - memmin].hh.UU.lh = mem[q - memmin].hh.UU.lh;
	mem[s - memmin].hh.rh = n;
	mem[q - memmin].hh.UU.lh = s;
	mem[s - memmin + 1].int_ = w;
      } else if (mem[mem[q - memmin].hh.UU.lh - memmin + 1].int_ < w)
	mem[mem[q - memmin].hh.UU.lh - memmin + 1].int_ = w;
    }
    /*:798*/
    else if (w > mem[curalign - memmin + 1].int_)
      mem[curalign - memmin + 1].int_ = w;
    mem[u - memmin].hh.UU.U2.b0 = 13;
    mem[u - memmin].hh.UU.U2.b1 = n;
    /*659:*/
    if (totalstretch[3] != 0)
      o = 3;
    else if (totalstretch[2] != 0)
      o = 2;
    else if (totalstretch[1] != 0)
      o = 1;
    else
      o = 0;   /*:659*/
    mem[u - memmin + 5].hh.UU.U2.b1 = o;
    mem[u - memmin + 6].int_ = totalstretch[o];
    /*665:*/
    if (totalshrink[3] != 0)
      o = 3;
    else if (totalshrink[2] != 0)
      o = 2;
    else if (totalshrink[1] != 0)
      o = 1;
    else
      o = 0;   /*:665*/
    mem[u - memmin + 5].hh.UU.U2.b0 = o;
    mem[u - memmin + 4].int_ = totalshrink[o];
    popnest();
    mem[curlist.tailfield - memmin].hh.rh = u;
    curlist.tailfield = u;   /*:796*/
    /*795:*/
    mem[curlist.tailfield - memmin].hh.rh = newglue(
	mem[mem[curalign - memmin].hh.rh - memmin + 1].hh.UU.lh);
    curlist.tailfield = mem[curlist.tailfield - memmin].hh.rh;
    mem[curlist.tailfield - memmin].hh.UU.U2.b1 = 12;   /*:795*/
    if (mem[curalign - memmin + 5].hh.UU.lh >= 257) {
      Result = true;
      goto _L10;
    }
    initspan(p);
  }
  alignstate = 1000000L;   /*406:*/
  do {
    getxtoken();   /*:406*/
  } while (curcmd == 10);
  curalign = p;
  initcol();
  Result = false;
_L10:
  return Result;
}


/*:791*/
/*799:*/
Static Void finrow()
{
  halfword p;

  if (curlist.modefield == -102) {
    p = hpack(mem[curlist.headfield - memmin].hh.rh, 0L, 1);
    popnest();
    appendtovlist(p);
    if (curhead != curtail) {
      mem[curlist.tailfield - memmin].hh.rh = mem[curhead - memmin].hh.rh;
      curlist.tailfield = curtail;
    }
  } else {
    p = vpackage(mem[curlist.headfield - memmin].hh.rh, 0L, 1, 1073741823L);
    popnest();
    mem[curlist.tailfield - memmin].hh.rh = p;
    curlist.tailfield = p;
    curlist.auxfield.hh.UU.lh = 1000;
  }
  mem[p - memmin].hh.UU.U2.b0 = 13;
  mem[p - memmin + 6].int_ = 0;
  if (eqtb[3419].hh.rh != 0)
    begintokenlist(eqtb[3419].hh.rh, 13);
  alignpeek();
}


/*:799*/
/*800:*/
Static Void doassignments PV();

Static Void resumeafterdisplay PV();

Static Void buildpage PV();


Static Void finalign()
{
  halfword p, q, r, s, u, v, n;
  scaled t, w, o, rulesave;
  memoryword auxsave;

  if (curgroup != 6)
    confusion(915);
  unsave();
  if (curgroup != 6)
    confusion(916);
  unsave();
  if (nest[nestptr-1].modefield == 203)
    o = eqtb[5844].int_;
  else
    o = 0;
  /*801:*/
  q = mem[mem[29992 - memmin].hh.rh - memmin].hh.rh;
  do {   /*804:*/
    flushlist((int)mem[q - memmin + 3].int_);
    flushlist((int)mem[q - memmin + 2].int_);
    p = mem[mem[q - memmin].hh.rh - memmin].hh.rh;
    if (mem[q - memmin + 1].int_ == -1073741824L) {   /*802:*/
      mem[q - memmin + 1].int_ = 0;
      r = mem[q - memmin].hh.rh;
      s = mem[r - memmin + 1].hh.UU.lh;
      if (s != 0) {
	mem[-memmin].hh.rh++;
	deleteglueref(s);
	mem[r - memmin + 1].hh.UU.lh = 0;
      }
    }  /*:802*/
    if (mem[q - memmin].hh.UU.lh != 29991) {   /*803:*/
      t = mem[q - memmin + 1].int_ +
	  mem[mem[mem[q - memmin].hh.rh - memmin + 1].hh.UU.lh - memmin + 1].int_;
      r = mem[q - memmin].hh.UU.lh;
      s = 29991;
      mem[s - memmin].hh.UU.lh = p;
      n = 1;
      do {
	mem[r - memmin + 1].int_ -= t;
	u = mem[r - memmin].hh.UU.lh;
	while (mem[r - memmin].hh.rh > n) {
	  s = mem[s - memmin].hh.UU.lh;
	  n = mem[mem[s - memmin].hh.UU.lh - memmin].hh.rh + 1;
	}
	if (mem[r - memmin].hh.rh < n) {
	  mem[r - memmin].hh.UU.lh = mem[s - memmin].hh.UU.lh;
	  mem[s - memmin].hh.UU.lh = r;
	  mem[r - memmin].hh.rh--;
	  s = r;
	} else {
	  if (mem[r - memmin + 1].int_ >
	      mem[mem[s - memmin].hh.UU.lh - memmin + 1].int_)
	    mem[mem[s - memmin].hh.UU.lh - memmin + 1].int_ =
	      mem[r - memmin + 1].int_;
	  freenode(r, 2);
	}
	r = u;
      } while (r != 29991);
    }
    /*:803*/
    mem[q - memmin].hh.UU.U2.b0 = 13;
    mem[q - memmin].hh.UU.U2.b1 = 0;
    mem[q - memmin + 3].int_ = 0;
    mem[q - memmin + 2].int_ = 0;
    mem[q - memmin + 5].hh.UU.U2.b1 = 0;
    mem[q - memmin + 5].hh.UU.U2.b0 = 0;
    mem[q - memmin + 6].int_ = 0;
    mem[q - memmin + 4].int_ = 0;
    q = p;   /*:801*/
  } while (q != 0);
  saveptr -= 2;
  packbeginline = -curlist.mlfield;
  if (curlist.modefield == -1) {
    rulesave = eqtb[5845].int_;
    eqtb[5845].int_ = 0;
    p = hpack(mem[29992 - memmin].hh.rh, savestack[saveptr+1].int_,
	      (int)savestack[saveptr].int_);
    eqtb[5845].int_ = rulesave;
  } else {
    q = mem[mem[29992 - memmin].hh.rh - memmin].hh.rh;
    do {
      mem[q - memmin + 3].int_ = mem[q - memmin + 1].int_;
      mem[q - memmin + 1].int_ = 0;
      q = mem[mem[q - memmin].hh.rh - memmin].hh.rh;
    } while (q != 0);
    p = vpackage(mem[29992 - memmin].hh.rh, savestack[saveptr+1].int_,
		 (int)savestack[saveptr].int_, 1073741823L);
    q = mem[mem[29992 - memmin].hh.rh - memmin].hh.rh;
    do {
      mem[q - memmin + 1].int_ = mem[q - memmin + 3].int_;
      mem[q - memmin + 3].int_ = 0;
      q = mem[mem[q - memmin].hh.rh - memmin].hh.rh;
    } while (q != 0);
  }
  packbeginline = 0;   /*:804*/
  /*805:*/
  q = mem[curlist.headfield - memmin].hh.rh;
  s = curlist.headfield;
  while (q != 0) {   /*:805*/
    if (q < himemmin) {
      if (mem[q - memmin].hh.UU.U2.b0 == 13) {   /*:807*/
	/*807:*/
	if (curlist.modefield == -1) {
	  mem[q - memmin].hh.UU.U2.b0 = 0;
	  mem[q - memmin + 1].int_ = mem[p - memmin + 1].int_;
	} else {
	  mem[q - memmin].hh.UU.U2.b0 = 1;
	  mem[q - memmin + 3].int_ = mem[p - memmin + 3].int_;
	}
	mem[q - memmin + 5].hh.UU.U2.b1 = mem[p - memmin + 5].hh.UU.U2.b1;
	mem[q - memmin + 5].hh.UU.U2.b0 = mem[p - memmin + 5].hh.UU.U2.b0;
	mem[q - memmin + 6].gr = mem[p - memmin + 6].gr;
	mem[q - memmin + 4].int_ = o;
	r = mem[mem[q - memmin + 5].hh.rh - memmin].hh.rh;
	s = mem[mem[p - memmin + 5].hh.rh - memmin].hh.rh;
	do {   /*808:*/
	  n = mem[r - memmin].hh.UU.U2.b1;
	  t = mem[s - memmin + 1].int_;
	  w = t;
	  u = 29996;
	  while (n > 0) {
	    n--;   /*809:*/
	    s = mem[s - memmin].hh.rh;
	    v = mem[s - memmin + 1].hh.UU.lh;
	    mem[u - memmin].hh.rh = newglue(v);
	    u = mem[u - memmin].hh.rh;
	    mem[u - memmin].hh.UU.U2.b1 = 12;
	    t += mem[v - memmin + 1].int_;
	    if (mem[p - memmin + 5].hh.UU.U2.b0 == 1) {
	      if (mem[v - memmin].hh.UU.U2.b0 == mem[p - memmin + 5].hh.UU.U2.b1)
		t += (long)floor(
		       mem[p - memmin + 6].gr * mem[v - memmin + 2].int_ + 0.5);
	    } else if (mem[p - memmin + 5].hh.UU.U2.b0 == 2) {
	      if (mem[v - memmin].hh.UU.U2.b1 == mem[p - memmin + 5].hh.UU.U2.b1)
		t -= (long)floor(
		       mem[p - memmin + 6].gr * mem[v - memmin + 3].int_ + 0.5);
	    }
	    s = mem[s - memmin].hh.rh;
	    mem[u - memmin].hh.rh = newnullbox();
	    u = mem[u - memmin].hh.rh;
	    t += mem[s - memmin + 1].int_;
	    if (curlist.modefield == -1)
	      mem[u - memmin + 1].int_ = mem[s - memmin + 1].int_;
	    else {
	      mem[u - memmin].hh.UU.U2.b0 = 1;
	      mem[u - memmin + 3].int_ = mem[s - memmin + 1].int_;
	    }
	  }
	  /*:809*/
	  if (curlist.modefield == -1) {   /*810:*/
	    mem[r - memmin + 3].int_ = mem[q - memmin + 3].int_;
	    mem[r - memmin + 2].int_ = mem[q - memmin + 2].int_;
	    if (t == mem[r - memmin + 1].int_) {
	      mem[r - memmin + 5].hh.UU.U2.b0 = 0;
	      mem[r - memmin + 5].hh.UU.U2.b1 = 0;
	      mem[r - memmin + 6].gr = 0.0;
	    } else if (t > mem[r - memmin + 1].int_) {
	      mem[r - memmin + 5].hh.UU.U2.b0 = 1;
	      if (mem[r - memmin + 6].int_ == 0)
		mem[r - memmin + 6].gr = 0.0;
	      else
		mem[r - memmin + 6].gr = (double)(t - mem[r - memmin + 1].int_) /
					 mem[r - memmin + 6].int_;
	    } else {
	      mem[r - memmin + 5].hh.UU.U2.b1 = mem[r - memmin + 5].hh.UU.U2.b0;
	      mem[r - memmin + 5].hh.UU.U2.b0 = 2;
	      if (mem[r - memmin + 4].int_ == 0)
		mem[r - memmin + 6].gr = 0.0;
	      else if (mem[r - memmin + 5].hh.UU.U2.b1 == 0 &&
		       mem[r - memmin + 1].int_ - t > mem[r - memmin + 4].int_)
		mem[r - memmin + 6].gr = 1.0;
	      else
		mem[r - memmin + 6].gr = (double)(mem[r - memmin + 1].int_ - t) /
					 mem[r - memmin + 4].int_;
	    }
	    mem[r - memmin + 1].int_ = w;
	    mem[r - memmin].hh.UU.U2.b0 = 0;
	  }
	  /*:810*/
	  else {
	    mem[r - memmin + 1].int_ = mem[q - memmin + 1].int_;
	    if (t == mem[r - memmin + 3].int_) {
	      mem[r - memmin + 5].hh.UU.U2.b0 = 0;
	      mem[r - memmin + 5].hh.UU.U2.b1 = 0;
	      mem[r - memmin + 6].gr = 0.0;
	    } else if (t > mem[r - memmin + 3].int_) {
	      mem[r - memmin + 5].hh.UU.U2.b0 = 1;
	      if (mem[r - memmin + 6].int_ == 0)
		mem[r - memmin + 6].gr = 0.0;
	      else
		mem[r - memmin + 6].gr = (double)(t - mem[r - memmin + 3].int_) /
					 mem[r - memmin + 6].int_;
	    } else {
	      mem[r - memmin + 5].hh.UU.U2.b1 = mem[r - memmin + 5].hh.UU.U2.b0;
	      mem[r - memmin + 5].hh.UU.U2.b0 = 2;
	      if (mem[r - memmin + 4].int_ == 0)
		mem[r - memmin + 6].gr = 0.0;
	      else if (mem[r - memmin + 5].hh.UU.U2.b1 == 0 &&
		       mem[r - memmin + 3].int_ - t > mem[r - memmin + 4].int_)
		mem[r - memmin + 6].gr = 1.0;
	      else
		mem[r - memmin + 6].gr = (double)(mem[r - memmin + 3].int_ - t) /
					 mem[r - memmin + 4].int_;
	    }
	    mem[r - memmin + 3].int_ = w;
	    mem[r - memmin].hh.UU.U2.b0 = 1;
	  }
	  /*811:*/
	  /*:811*/
	  mem[r - memmin + 4].int_ = 0;
	  if (u != 29996) {
	    mem[u - memmin].hh.rh = mem[r - memmin].hh.rh;
	    mem[r - memmin].hh.rh = mem[29996 - memmin].hh.rh;
	    r = u;
	  }  /*:808*/
	  r = mem[mem[r - memmin].hh.rh - memmin].hh.rh;
	  s = mem[mem[s - memmin].hh.rh - memmin].hh.rh;
	} while (r != 0);
      } else if (mem[q - memmin].hh.UU.U2.b0 == 2) {   /*806:*/
	if (mem[q - memmin + 1].int_ == -1073741824L)
	  mem[q - memmin + 1].int_ = mem[p - memmin + 1].int_;
	if (mem[q - memmin + 3].int_ == -1073741824L)
	  mem[q - memmin + 3].int_ = mem[p - memmin + 3].int_;
	if (mem[q - memmin + 2].int_ == -1073741824L)
	  mem[q - memmin + 2].int_ = mem[p - memmin + 2].int_;
	if (o != 0) {
	  r = mem[q - memmin].hh.rh;
	  mem[q - memmin].hh.rh = 0;
	  q = hpack(q, 0L, 1);
	  mem[q - memmin + 4].int_ = o;
	  mem[q - memmin].hh.rh = r;
	  mem[s - memmin].hh.rh = q;
	}
      }
    }
    s = q;
    q = mem[q - memmin].hh.rh;
  }
  flushnodelist(p);
  popalignment();
  /*812:*/
  auxsave = curlist.auxfield;
  p = mem[curlist.headfield - memmin].hh.rh;
  q = curlist.tailfield;
  popnest();
  if (curlist.modefield == 203) {   /*1206:*/
    doassignments();
    if (curcmd != 3) {   /*1207:*/
      printnl(262);
      print(1170L);
      helpptr = 2;
      helpline[1] = 895;
      helpline[0] = 896;
      backerror();
    }
    /*:1207*/
    else {
      getxtoken();
      if (curcmd != 3) {
	printnl(262);
	print(1166L);
	helpptr = 2;
	helpline[1] = 1167;
	helpline[0] = 1168;
	backerror();
      }
    }
    /*1197:*/
    /*:1197*/
    popnest();
    mem[curlist.tailfield - memmin].hh.rh = newpenalty(eqtb[5273].int_);
    curlist.tailfield = mem[curlist.tailfield - memmin].hh.rh;
    mem[curlist.tailfield - memmin].hh.rh = newparamglue(3);
    curlist.tailfield = mem[curlist.tailfield - memmin].hh.rh;
    mem[curlist.tailfield - memmin].hh.rh = p;
    if (p != 0)
      curlist.tailfield = q;
    mem[curlist.tailfield - memmin].hh.rh = newpenalty(eqtb[5274].int_);
    curlist.tailfield = mem[curlist.tailfield - memmin].hh.rh;
    mem[curlist.tailfield - memmin].hh.rh = newparamglue(4);
    curlist.tailfield = mem[curlist.tailfield - memmin].hh.rh;
    curlist.auxfield.int_ = auxsave.int_;
    resumeafterdisplay();
    return;
  }
  /*:1206*/
  curlist.auxfield = auxsave;
  mem[curlist.tailfield - memmin].hh.rh = p;
  if (p != 0)
    curlist.tailfield = q;
  if (curlist.modefield == 1) {
    buildpage();
    /*:812*/
  }

  /*:806*/
}


/*785:*/
Static Void alignpeek()
{
_L20:
  alignstate = 1000000L;
  /*406:*/
  do {
    getxtoken();
    /*:406*/
  } while (curcmd == 10);
  if (curcmd == 34) {
    scanleftbrace();
    newsavelevel(7);
    if (curlist.modefield == -1)
      normalparagraph();
    return;
  }
  if (curcmd == 2) {
    finalign();
    return;
  }
  if (curcmd == 5 && curchr == 258)
    goto _L20;
  initrow();
  initcol();
}


/*:785*/
/*:800*/
/*815:*/
/*826:*/
Static halfword finiteshrink(p)
halfword p;
{
  halfword q;

  if (noshrinkerroryet) {
    noshrinkerroryet = false;
    /*if eqtb[5295].int>0 then enddiagnostic(true);*/
    printnl(262);
    print(917L);
    helpptr = 5;
    helpline[4] = 918;
    helpline[3] = 919;
    helpline[2] = 920;
    helpline[1] = 921;
    helpline[0] = 922;
    error();
    /*if eqtb[5295].int>0 then begindiagnostic;*/
  }
  q = newspec(p);
  mem[q - memmin].hh.UU.U2.b1 = 0;
  deleteglueref(p);
  return q;
}


/*:826*/
/*829:*/
Static Void trybreak(pi, breaktype)
long pi;
smallnumber breaktype;
{
  halfword r;
  halfword prevr = 29993, oldl = 0;
  boolean nobreakyet = true;
  /*830:*/
  halfword prevprevr, s, q, v;
  long t;
  internalfontnumber f;
  halfword l;
  boolean noderstaysactive;
  scaled linewidth, shortfall;
  char fitclass;
  halfword b;
  long d;
  boolean artificialdemerits;

  /*:830*/
  /*831:*/
  if (labs(pi) >= 10000) {
    if (pi > 0)
      goto _L10;
    pi = -10000;   /*:831*/
  }
  curactivewidth[0] = activewidth[0];
  curactivewidth[1] = activewidth[1];
  curactivewidth[2] = activewidth[2];
  curactivewidth[3] = activewidth[3];
  curactivewidth[4] = activewidth[4];
  curactivewidth[5] = activewidth[5];
  while (true) {
_L22:
    r = mem[prevr - memmin].hh.rh;
    /*832:*/
    if (mem[r - memmin].hh.UU.U2.b0 == 2) {   /*:832*/
      curactivewidth[0] += mem[r - memmin + 1].int_;
      curactivewidth[1] += mem[r - memmin + 2].int_;
      curactivewidth[2] += mem[r - memmin + 3].int_;
      curactivewidth[3] += mem[r - memmin + 4].int_;
      curactivewidth[4] += mem[r - memmin + 5].int_;
      curactivewidth[5] += mem[r - memmin + 6].int_;
      prevprevr = prevr;
      prevr = r;
      goto _L22;
    }
    /*835:*/
    l = mem[r - memmin + 1].hh.UU.lh;
    if (l > oldl) {   /*:835*/
      if (minimumdemerits < 1073741823L && (oldl != easyline || r == 29993))
      {   /*836:*/
	if (nobreakyet) {   /*837:*/
	  nobreakyet = false;
	  breakwidth[0] = background[0];
	  breakwidth[1] = background[1];
	  breakwidth[2] = background[2];
	  breakwidth[3] = background[3];
	  breakwidth[4] = background[4];
	  breakwidth[5] = background[5];
	  s = curp;
	  if (breaktype > 0) {
	    if (curp != 0) {   /*840:*/
	      t = mem[curp - memmin].hh.UU.U2.b1;
	      v = curp;
	      s = mem[curp - memmin + 1].hh.rh;
	      while (t > 0) {
		t--;
		v = mem[v - memmin].hh.rh;
		/*841:*/
		if (v >= himemmin) {
		  f = mem[v - memmin].hh.UU.U2.b0;
		  breakwidth[0] -= fontinfo[widthbase[f] +
			  fontinfo[charbase[f] + mem[v - memmin].hh.UU.U2.b1].
			      qqqq.b0].int_;
/* p2c: tex.p, line 3682: 
 * Note: Line breaker spent 0.0 seconds, 5000 tries on line 14498 [251] */
		  continue;
		}
		switch (mem[v - memmin].hh.UU.U2.b0) {   /*:841*/

		case 6:
		  f = mem[v - memmin + 1].hh.UU.U2.b0;
		  breakwidth[0] -=
		    fontinfo[widthbase[f] +
			     fontinfo[charbase[f] +
				      mem[v - memmin + 1].hh.UU.U2.b1].qqqq.
			     b0].int_;
/* p2c: tex.p, line 3682: 
 * Note: Line breaker spent 0.0 seconds, 5000 tries on line 14511 [251] */
		  break;

		case 0:
		case 1:
		case 2:
		case 11:
		  breakwidth[0] -= mem[v - memmin + 1].int_;
		  break;

		default:
		  confusion(923);
		  break;
		}
	      }
	      while (s != 0) {   /*842:*/
		if (s >= himemmin) {
		  f = mem[s - memmin].hh.UU.U2.b0;
		  breakwidth[0] += fontinfo[widthbase[f] +
			  fontinfo[charbase[f] + mem[s - memmin].hh.UU.U2.b1].
			      qqqq.b0].int_;
/* p2c: tex.p, line 3682: 
 * Note: Line breaker spent 0.0 seconds, 5000 tries on line 14533 [251] */
		} else {
		  switch (mem[s - memmin].hh.UU.U2.b0) {   /*:842*/

		  case 6:
		    f = mem[s - memmin + 1].hh.UU.U2.b0;
		    breakwidth[0] +=
		      fontinfo[widthbase[f] + fontinfo[charbase[f] +
				    mem[s - memmin + 1].hh.UU.U2.b1].qqqq.b0].
			int_;
/* p2c: tex.p, line 3682: 
 * Note: Line breaker spent 0.0 seconds, 5000 tries on line 14544 [251] */
		    break;

		  case 0:
		  case 1:
		  case 2:
		  case 11:
		    breakwidth[0] += mem[s - memmin + 1].int_;
		    break;

		  default:
		    confusion(924);
		    break;
		  }
		}
		s = mem[s - memmin].hh.rh;
	      }
	      breakwidth[0] += discwidth;
	      if (mem[curp - memmin + 1].hh.rh == 0)
		s = mem[v - memmin].hh.rh;
	    }  /*:840*/
	  }
	  while (s != 0) {
	    if (s >= himemmin)
	      goto _L30;
	    switch (mem[s - memmin].hh.UU.U2.b0) {

	    case 10:   /*838:*/
	      v = mem[s - memmin + 1].hh.UU.lh;
	      breakwidth[0] -= mem[v - memmin + 1].int_;
	      breakwidth[mem[v - memmin].hh.UU.U2.b0 + 1] -=
		mem[v - memmin + 2].int_;
	      breakwidth[5] -= mem[v - memmin + 3].int_;
	      break;
	      /*:838*/

	    case 12:
	      /* blank case */
	      break;

	    case 9:
	      breakwidth[0] -= mem[s - memmin + 1].int_;
	      break;

	    case 11:
	      if (mem[s - memmin].hh.UU.U2.b1 != 1)
		goto _L30;
	      breakwidth[0] -= mem[s - memmin + 1].int_;
	      break;

	    default:
	      goto _L30;
	      break;
	    }
	    s = mem[s - memmin].hh.rh;
	  }
_L30: ;
	}  /*:837*/
	/*843:*/
	if (mem[prevr - memmin].hh.UU.U2.b0 == 2) {
	  mem[prevr - memmin + 1].int_ += breakwidth[0] - curactivewidth[0];
	  mem[prevr - memmin + 2].int_ += breakwidth[1] - curactivewidth[1];
	  mem[prevr - memmin + 3].int_ += breakwidth[2] - curactivewidth[2];
	  mem[prevr - memmin + 4].int_ += breakwidth[3] - curactivewidth[3];
	  mem[prevr - memmin + 5].int_ += breakwidth[4] - curactivewidth[4];
	  mem[prevr - memmin + 6].int_ += breakwidth[5] - curactivewidth[5];
	} else if (prevr == 29993) {
	  activewidth[0] = breakwidth[0];
	  activewidth[1] = breakwidth[1];
	  activewidth[2] = breakwidth[2];
	  activewidth[3] = breakwidth[3];
	  activewidth[4] = breakwidth[4];
	  activewidth[5] = breakwidth[5];
	} else {
	  q = getnode(7L);
	  mem[q - memmin].hh.rh = r;
	  mem[q - memmin].hh.UU.U2.b0 = 2;
	  mem[q - memmin].hh.UU.U2.b1 = 0;
	  mem[q - memmin + 1].int_ = breakwidth[0] - curactivewidth[0];
	  mem[q - memmin + 2].int_ = breakwidth[1] - curactivewidth[1];
	  mem[q - memmin + 3].int_ = breakwidth[2] - curactivewidth[2];
	  mem[q - memmin + 4].int_ = breakwidth[3] - curactivewidth[3];
	  mem[q - memmin + 5].int_ = breakwidth[4] - curactivewidth[4];
	  mem[q - memmin + 6].int_ = breakwidth[5] - curactivewidth[5];
	  mem[prevr - memmin].hh.rh = q;
	  prevprevr = prevr;
	  prevr = q;
	  /*:843*/
	}
	if (labs(eqtb[5278].int_) >= 1073741823L - minimumdemerits)
	  minimumdemerits = 1073741822L;
	else
	  minimumdemerits += labs(eqtb[5278].int_);
	for (fitclass = 0; fitclass <= 3; fitclass++) {
	  if (minimaldemerits[fitclass] <= minimumdemerits) {   /*845:*/
	    q = getnode(2L);
	    mem[q - memmin].hh.rh = passive;
	    passive = q;
	    mem[q - memmin + 1].hh.rh = curp;
	    /*passnumber:=passnumber+1;
mem[q].hh.lh:=passnumber;*/
	    mem[q - memmin + 1].hh.UU.lh = bestplace[fitclass];
	    q = getnode(3L);
	    mem[q - memmin + 1].hh.rh = passive;
	    mem[q - memmin + 1].hh.UU.lh = bestplline[fitclass] + 1;
	    mem[q - memmin].hh.UU.U2.b1 = fitclass;
	    mem[q - memmin].hh.UU.U2.b0 = breaktype;
	    mem[q - memmin + 2].int_ = minimaldemerits[fitclass];
	    mem[q - memmin].hh.rh = r;
	    mem[prevr - memmin].hh.rh = q;
	    prevr = q;
	    /*if eqtb[5295].int>0 then[846:]begin printnl(925);
printint(mem[passive].hh.lh);print(926);printint(mem[q+1].hh.lh-1);
printchar(46);printint(fitclass);if breaktype=1 then printchar(45);
print(927);printint(mem[q+2].int);print(928);
if mem[passive+1].hh.lh=0 then printchar(48)else printint(mem[mem[
passive+1].hh.lh].hh.lh);end[:846];*/
	  }  /*:845*/
	  minimaldemerits[fitclass] = 1073741823L;
	}
	minimumdemerits = 1073741823L;
	/*844:*/
	if (r != 29993) {   /*:844*/
	  q = getnode(7L);
	  mem[q - memmin].hh.rh = r;
	  mem[q - memmin].hh.UU.U2.b0 = 2;
	  mem[q - memmin].hh.UU.U2.b1 = 0;
	  mem[q - memmin + 1].int_ = curactivewidth[0] - breakwidth[0];
	  mem[q - memmin + 2].int_ = curactivewidth[1] - breakwidth[1];
	  mem[q - memmin + 3].int_ = curactivewidth[2] - breakwidth[2];
	  mem[q - memmin + 4].int_ = curactivewidth[3] - breakwidth[3];
	  mem[q - memmin + 5].int_ = curactivewidth[4] - breakwidth[4];
	  mem[q - memmin + 6].int_ = curactivewidth[5] - breakwidth[5];
	  mem[prevr - memmin].hh.rh = q;
	  prevprevr = prevr;
	  prevr = q;
	}
      }
      /*:836*/
      if (r == 29993)
	goto _L10;
      /*850:*/
      if (l > easyline) {
	linewidth = secondwidth;
	oldl = 65534L;
      } else {
	oldl = l;
	if (l > lastspecialline)
	  linewidth = secondwidth;
	else if (eqtb[3411].hh.rh == 0)
	  linewidth = firstwidth;
	else
	  linewidth = mem[eqtb[3411].hh.rh + l * 2 - memmin].int_;
      }
    }
    /*851:*/
    /*:850*/
    artificialdemerits = false;
    shortfall = linewidth - curactivewidth[0];
    if (shortfall > 0) {   /*852:*/
      if (curactivewidth[2] != 0 || curactivewidth[3] != 0 ||
	  curactivewidth[4] != 0) {
	b = 0;
	fitclass = 2;
      } else {
	if (shortfall > 7230584L) {
	  if (curactivewidth[1] < 1663497L) {
	    b = 10000;
	    fitclass = 0;
	    goto _L31;
	  }
	}
	b = badness(shortfall, curactivewidth[1]);
	if (b > 12) {
	  if (b > 99)
	    fitclass = 0;
	  else
	    fitclass = 1;
	} else
	  fitclass = 2;
_L31: ;
      }
    } else {
      /*:852*/
      if (-shortfall > curactivewidth[5])
	b = 10001;
      else
	b = badness(-shortfall, curactivewidth[5]);
      if (b > 12)
	fitclass = 3;
      else
	fitclass = 2;
    }
    /*853:*/
    /*:853*/
    if (b > 10000 || pi == -10000) {   /*854:*/
      if (finalpass && minimumdemerits == 1073741823L &&
	  mem[r - memmin].hh.rh == 29993 && prevr == 29993)
	artificialdemerits = true;
      else if (b > threshold)
	goto _L60;
      noderstaysactive = false;
    }
    /*:854*/
    else {
      prevr = r;
      if (b > threshold)
	goto _L22;
      noderstaysactive = true;
    }
    /*855:*/
    if (artificialdemerits)
      d = 0;
    else {
      /*859:*/
      d = eqtb[5264].int_ + b;
      if (labs(d) >= 10000)
	d = 100000000L;
      else
	d *= d;
      if (pi != 0) {
	if (pi > 0)
	  d += pi * pi;
	else if (pi > -10000)
	  d -= pi * pi;
      }
      if (breaktype == 1 && mem[r - memmin].hh.UU.U2.b0 == 1) {
	if (curp != 0)
	  d += eqtb[5276].int_;
	else
	  d += eqtb[5277].int_;
      }
      if (abs(fitclass - mem[r - memmin].hh.UU.U2.b1) > 1)
	d += eqtb[5278].int_;
    }
    /*:859*/
    /*if eqtb[5295].int>0 then[856:]begin if printednode<>curp then[857:]
begin printnl(338);
if curp=0 then shortdisplay(mem[printednode].hh.rh)else begin savelink:=
mem[curp].hh.rh;mem[curp].hh.rh:=0;printnl(338);
shortdisplay(mem[printednode].hh.rh);mem[curp].hh.rh:=savelink;end;
printednode:=curp;end[:857];printnl(64);
if curp=0 then printesc(597)else if mem[curp].hh.b0<>10 then begin if
mem[curp].hh.b0=12 then printesc(531)else if mem[curp].hh.b0=7 then
printesc(349)else if mem[curp].hh.b0=11 then printesc(340)else printesc(
343);end;print(929);
if mem[r+1].hh.rh=0 then printchar(48)else printint(mem[mem[r+1].hh.rh].
hh.lh);print(930);if b>10000 then printchar(42)else printint(b);
print(931);printint(pi);print(932);
if artificialdemerits then printchar(42)else printint(d);end[:856];*/
    d += mem[r - memmin + 2].int_;
    if (d <= minimaldemerits[fitclass]) {
      minimaldemerits[fitclass] = d;
      bestplace[fitclass] = mem[r - memmin + 1].hh.rh;
      bestplline[fitclass] = l;
      if (d < minimumdemerits)
	minimumdemerits = d;
    }  /*:855*/
    if (noderstaysactive)
      goto _L22;
_L60:   /*860:*/
    mem[prevr - memmin].hh.rh = mem[r - memmin].hh.rh;
    freenode(r, 3);
    if (prevr == 29993) {   /*861:*/
      r = mem[29993 - memmin].hh.rh;
      if (mem[r - memmin].hh.UU.U2.b0 != 2)
	continue;
      activewidth[0] += mem[r - memmin + 1].int_;
      activewidth[1] += mem[r - memmin + 2].int_;
      activewidth[2] += mem[r - memmin + 3].int_;
      activewidth[3] += mem[r - memmin + 4].int_;
      activewidth[4] += mem[r - memmin + 5].int_;
      activewidth[5] += mem[r - memmin + 6].int_;
      curactivewidth[0] = activewidth[0];
      curactivewidth[1] = activewidth[1];
      curactivewidth[2] = activewidth[2];
      curactivewidth[3] = activewidth[3];
      curactivewidth[4] = activewidth[4];
      curactivewidth[5] = activewidth[5];
      mem[29993 - memmin].hh.rh = mem[r - memmin].hh.rh;
      freenode(r, 7);
      continue;
    }
    /*:861*/
    if (mem[prevr - memmin].hh.UU.U2.b0 != 2)   /*:860*/
      continue;
    r = mem[prevr - memmin].hh.rh;
    if (r == 29993) {
      curactivewidth[0] -= mem[prevr - memmin + 1].int_;
      curactivewidth[1] -= mem[prevr - memmin + 2].int_;
      curactivewidth[2] -= mem[prevr - memmin + 3].int_;
      curactivewidth[3] -= mem[prevr - memmin + 4].int_;
      curactivewidth[4] -= mem[prevr - memmin + 5].int_;
      curactivewidth[5] -= mem[prevr - memmin + 6].int_;
      mem[prevprevr - memmin].hh.rh = 29993;
      freenode(prevr, 7);
      prevr = prevprevr;
      continue;
    }
    if (mem[r - memmin].hh.UU.U2.b0 != 2)
      continue;
    curactivewidth[0] += mem[r - memmin + 1].int_;
    curactivewidth[1] += mem[r - memmin + 2].int_;
    curactivewidth[2] += mem[r - memmin + 3].int_;
    curactivewidth[3] += mem[r - memmin + 4].int_;
    curactivewidth[4] += mem[r - memmin + 5].int_;
    curactivewidth[5] += mem[r - memmin + 6].int_;
    mem[prevr - memmin + 1].int_ += mem[r - memmin + 1].int_;
    mem[prevr - memmin + 2].int_ += mem[r - memmin + 2].int_;
    mem[prevr - memmin + 3].int_ += mem[r - memmin + 3].int_;
    mem[prevr - memmin + 4].int_ += mem[r - memmin + 4].int_;
    mem[prevr - memmin + 5].int_ += mem[r - memmin + 5].int_;
    mem[prevr - memmin + 6].int_ += mem[r - memmin + 6].int_;
    mem[prevr - memmin].hh.rh = mem[r - memmin].hh.rh;
    freenode(r, 7);
  }
  /*:851*/
_L10: ;
  /*[858:]if curp=printednode then if curp<>0 then if mem[curp].hh.b0=7
then begin t:=mem[curp].hh.b1;while t>0 do begin t:=t-1;
printednode:=mem[printednode].hh.rh;end;end[:858]*/
}


/*:829*/
/*877:*/
Static Void postlinebreak(finalwidowpenalty)
long finalwidowpenalty;
{   /*878:*/
  halfword q, r, s;
  boolean discbreak, postdiscbreak;
  scaled curwidth, curindent;
  quarterword t;
  long pen;
  halfword curline;

  q = mem[bestbet - memmin + 1].hh.rh;
  curp = 0;
  do {
    r = q;
    q = mem[q - memmin + 1].hh.UU.lh;
    mem[r - memmin + 1].hh.UU.lh = curp;
    curp = r;   /*:878*/
  } while (q != 0);
  curline = curlist.pgfield + 1;
  do {   /*880:*/
    q = mem[curp - memmin + 1].hh.rh;
    discbreak = false;
    postdiscbreak = false;
    if (q != 0) {
      if (mem[q - memmin].hh.UU.U2.b0 == 10) {
	deleteglueref(mem[q - memmin + 1].hh.UU.lh);
	mem[q - memmin + 1].hh.UU.lh = eqtb[2889].hh.rh;
	mem[q - memmin].hh.UU.U2.b1 = 9;
	mem[eqtb[2889].hh.rh - memmin].hh.rh++;
	goto _L30;
      }
      if (mem[q - memmin].hh.UU.U2.b0 == 7) {   /*882:*/
	t = mem[q - memmin].hh.UU.U2.b1;
	/*883:*/
	if (t == 0)
	  r = mem[q - memmin].hh.rh;
	else {
	  r = q;
	  while (t > 1) {
	    r = mem[r - memmin].hh.rh;
	    t--;
	  }
	  s = mem[r - memmin].hh.rh;
	  r = mem[s - memmin].hh.rh;
	  mem[s - memmin].hh.rh = 0;
	  flushnodelist(mem[q - memmin].hh.rh);
	  mem[q - memmin].hh.UU.U2.b1 = 0;
	}
	/*:883*/
	if (mem[q - memmin + 1].hh.rh != 0) {   /*884:*/
	  s = mem[q - memmin + 1].hh.rh;
	  while (mem[s - memmin].hh.rh != 0)
	    s = mem[s - memmin].hh.rh;
	  mem[s - memmin].hh.rh = r;
	  r = mem[q - memmin + 1].hh.rh;
	  mem[q - memmin + 1].hh.rh = 0;
	  postdiscbreak = true;
	}  /*:884*/
	if (mem[q - memmin + 1].hh.UU.lh != 0) {   /*885:*/
	  s = mem[q - memmin + 1].hh.UU.lh;
	  mem[q - memmin].hh.rh = s;
	  while (mem[s - memmin].hh.rh != 0)
	    s = mem[s - memmin].hh.rh;
	  mem[q - memmin + 1].hh.UU.lh = 0;
	  q = s;
	}
	/*:885*/
	mem[q - memmin].hh.rh = r;
	discbreak = true;
      }
      /*:882*/
      else if (mem[q - memmin].hh.UU.U2.b0 == 9 ||
	       mem[q - memmin].hh.UU.U2.b0 == 11)
	mem[q - memmin + 1].int_ = 0;
    } else {
      q = 29997;
      while (mem[q - memmin].hh.rh != 0)
	q = mem[q - memmin].hh.rh;
    }
    /*886:*/
    r = newparamglue(8);
    mem[r - memmin].hh.rh = mem[q - memmin].hh.rh;
    mem[q - memmin].hh.rh = r;
    q = r;   /*:886*/
_L30:   /*:881*/
    /*887:*/
    r = mem[q - memmin].hh.rh;
    mem[q - memmin].hh.rh = 0;
    q = mem[29997 - memmin].hh.rh;
    mem[29997 - memmin].hh.rh = r;
    if (eqtb[2888].hh.rh != 0) {
      r = newparamglue(7);
      mem[r - memmin].hh.rh = q;
      q = r;
    }  /*:887*/
    /*889:*/
    if (curline > lastspecialline) {
      curwidth = secondwidth;
      curindent = secondindent;
    } else if (eqtb[3411].hh.rh == 0) {
      curwidth = firstwidth;
      curindent = firstindent;
    } else {
      curwidth = mem[eqtb[3411].hh.rh + curline * 2 - memmin].int_;
      curindent = mem[eqtb[3411].hh.rh + curline * 2 - memmin - 1].int_;
    }
    adjusttail = 29995;
    justbox = hpack(q, curwidth, 0);
    mem[justbox - memmin + 4].int_ = curindent;   /*:889*/
    /*888:*/
    appendtovlist(justbox);
    if (29995 != adjusttail) {
      mem[curlist.tailfield - memmin].hh.rh = mem[29995 - memmin].hh.rh;
      curlist.tailfield = adjusttail;
    }
    adjusttail = 0;   /*:888*/
    /*890:*/
    if (curline + 1 != bestline) {   /*:890*/
      pen = eqtb[5275].int_;
      if (curline == curlist.pgfield + 1)
	pen += eqtb[5267].int_;
      if (curline + 2 == bestline)
	pen += finalwidowpenalty;
      if (discbreak)
	pen += eqtb[5270].int_;
      if (pen != 0) {
	r = newpenalty(pen);
	mem[curlist.tailfield - memmin].hh.rh = r;
	curlist.tailfield = r;
      }
    }
    /*:880*/
    curline++;
    curp = mem[curp - memmin + 1].hh.UU.lh;
    if (curp != 0) {
      if (!postdiscbreak) {   /*879:*/
	r = 29997;
	while (true) {
	  q = mem[r - memmin].hh.rh;
	  if (q == mem[curp - memmin + 1].hh.rh)
	    goto _L31;
	  if (q >= himemmin)
	    goto _L31;
	  if (mem[q - memmin].hh.UU.U2.b0 < 9)
	    goto _L31;
	  if (mem[q - memmin].hh.UU.U2.b0 == 11) {
	    if (mem[q - memmin].hh.UU.U2.b1 != 1)
	      goto _L31;
	  }
	  r = q;
	}
_L31:
	if (r != 29997) {
	  mem[r - memmin].hh.rh = 0;
	  flushnodelist(mem[29997 - memmin].hh.rh);
	  mem[29997 - memmin].hh.rh = q;
	}
      }  /*:879*/
    }
  } while (curp != 0);
  /*881:*/
  if (curline != bestline || mem[29997 - memmin].hh.rh != 0)
    confusion(939);
  curlist.pgfield = bestline - 1;
}


/*:877*/
/*895:*/
/*906:*/
Static smallnumber reconstitute(j, n, bchar, hchar)
smallnumber j, n;
halfword bchar, hchar;
{
  halfword p;
  halfword t = 29996;
  fourquarters q;
  halfword currh, testchar;
  scaled w = 0;
  fontindex k;

  hyphenpassed = 0;
  mem[29996 - memmin].hh.rh = 0;
  /*908:*/
  curl = hu[j];
  curq = t;
  if (j == 0) {
    ligaturepresent = initlig;
    p = initlist;
    if (ligaturepresent)
      lfthit = initlft;
    while (p > 0) {
      mem[t - memmin].hh.rh = getavail();
      t = mem[t - memmin].hh.rh;
      mem[t - memmin].hh.UU.U2.b0 = hf;
      mem[t - memmin].hh.UU.U2.b1 = mem[p - memmin].hh.UU.U2.b1;
      p = mem[p - memmin].hh.rh;
    }
  } else if (curl < 256) {
    mem[t - memmin].hh.rh = getavail();
    t = mem[t - memmin].hh.rh;
    mem[t - memmin].hh.UU.U2.b0 = hf;
    mem[t - memmin].hh.UU.U2.b1 = curl;
  }
  ligstack = 0;
  if (j < n)
    curr = hu[j+1];
  else
    curr = bchar;
  if (hyf[j] & 1)
    currh = hchar;
  else
    currh = 256;
  /*:908*/
_L22:   /*909:*/
  if (curl == 256) {
    k = bcharlabel[hf];
    if (k == 0)
      goto _L30;
    q = fontinfo[k].qqqq;
  } else {
    q = fontinfo[charbase[hf] + curl].qqqq;
    if ((q.b2 & 3) != 1)
      goto _L30;
    k = ligkernbase[hf] + q.b3;
    q = fontinfo[k].qqqq;
    if (q.b0 > 128) {
      k = ligkernbase[hf] + q.b2 * 256 + q.b3;
      q = fontinfo[k].qqqq;
    }
  }
  if (currh < 256)
    testchar = currh;
  else
    testchar = curr;
  while (true) {
    if (q.b1 == testchar) {
      if (q.b0 <= 128) {
	if (currh < 256) {
	  hyphenpassed = j;
	  hchar = 256;
	  currh = 256;
	  goto _L22;
	} else {
	  if (hchar < 256) {
	    if (hyf[j] & 1) {
	      hyphenpassed = j;
	      hchar = 256;
	    }
	  }
	  if (q.b2 < 128) {   /*911:*/
	    if (curl == 256)
	      lfthit = true;
	    if (j == n) {
	      if (ligstack == 0)
		rthit = true;
	    }
	    if (interrupt != 0)
	      pauseforinstructions();
	    switch (q.b2) {

	    case 1:
	    case 5:
	      curl = q.b3;
	      ligaturepresent = true;
	      break;

	    case 2:
	    case 6:
	      curr = q.b3;
	      if (ligstack > 0)
		mem[ligstack - memmin].hh.UU.U2.b1 = curr;
	      else {
		ligstack = newligitem(curr);
		if (j == n)
		  bchar = 256;
		else {
		  p = getavail();
		  mem[ligstack - memmin + 1].hh.rh = p;
		  mem[p - memmin].hh.UU.U2.b1 = hu[j+1];
		  mem[p - memmin].hh.UU.U2.b0 = hf;
		}
	      }
	      break;

	    case 3:
	      curr = q.b3;
	      p = ligstack;
	      ligstack = newligitem(curr);
	      mem[ligstack - memmin].hh.rh = p;
	      break;

	    case 7:
	    case 11:
	      if (ligaturepresent) {
		p = newligature(hf, curl, mem[curq - memmin].hh.rh);
		if (lfthit) {
		  mem[p - memmin].hh.UU.U2.b1 = 2;
		  lfthit = false;
		}
		if (false) {
		  if (ligstack == 0) {
		    mem[p - memmin].hh.UU.U2.b1++;
		    rthit = false;
		  }
		}
		mem[curq - memmin].hh.rh = p;
		t = p;
		ligaturepresent = false;
	      }
	      curq = t;
	      curl = q.b3;
	      ligaturepresent = true;
	      break;

	    default:
	      curl = q.b3;
	      ligaturepresent = true;
	      if (ligstack > 0) {
		if (mem[ligstack - memmin + 1].hh.rh > 0) {
		  mem[t - memmin].hh.rh = mem[ligstack - memmin + 1].hh.rh;
		  t = mem[t - memmin].hh.rh;
		  j++;
		}
		p = ligstack;
		ligstack = mem[p - memmin].hh.rh;
		freenode(p, 2);
		if (ligstack == 0) {
		  if (j < n)
		    curr = hu[j+1];
		  else
		    curr = bchar;
		  if (hyf[j] & 1)
		    currh = hchar;
		  else
		    currh = 256;
		} else
		  curr = mem[ligstack - memmin].hh.UU.U2.b1;
	      } else if (j == n)
		goto _L30;
	      else {
		mem[t - memmin].hh.rh = getavail();
		t = mem[t - memmin].hh.rh;
		mem[t - memmin].hh.UU.U2.b0 = hf;
		mem[t - memmin].hh.UU.U2.b1 = curr;
		j++;
		if (j < n)
		  curr = hu[j+1];
		else
		  curr = bchar;
		if (hyf[j] & 1)
		  currh = hchar;
		else
		  currh = 256;
	      }
	      break;
	    }
	    if (q.b2 > 4) {
	      if (q.b2 != 7)
		goto _L30;
	    }
	    goto _L22;
	  }  /*:911*/
	  w = fontinfo[kernbase[hf] + q.b2 * 256 + q.b3].int_;
	  goto _L30;
	}
      }
    }
    if (q.b0 >= 128) {
      if (currh == 256)
	goto _L30;
      else {
	currh = 256;
	goto _L22;
      }
    }
    k += q.b0 + 1;
    q = fontinfo[k].qqqq;
  }
_L30:   /*:909*/
  /*910:*/
  if (ligaturepresent) {
    p = newligature(hf, curl, mem[curq - memmin].hh.rh);
    if (lfthit) {
      mem[p - memmin].hh.UU.U2.b1 = 2;
      lfthit = false;
    }
    if (rthit) {
      if (ligstack == 0) {
	mem[p - memmin].hh.UU.U2.b1++;
	rthit = false;
      }
    }
    mem[curq - memmin].hh.rh = p;
    t = p;
    ligaturepresent = false;
  }
  if (w != 0) {
    mem[t - memmin].hh.rh = newkern(w);
    t = mem[t - memmin].hh.rh;
    w = 0;
  }
  if (ligstack <= 0) {
    return j;
  }  /*:910*/
  curq = t;
  curl = mem[ligstack - memmin].hh.UU.U2.b1;
  ligaturepresent = true;
  if (mem[ligstack - memmin + 1].hh.rh > 0) {
    mem[t - memmin].hh.rh = mem[ligstack - memmin + 1].hh.rh;
    t = mem[t - memmin].hh.rh;
    j++;
  }
  p = ligstack;
  ligstack = mem[p - memmin].hh.rh;
  freenode(p, 2);
  if (ligstack == 0) {
    if (j < n)
      curr = hu[j+1];
    else
      curr = bchar;
    if (hyf[j] & 1)
      currh = hchar;
    else
      currh = 256;
  } else
    curr = mem[ligstack - memmin].hh.UU.U2.b1;
  goto _L22;
/* p2c: tex.p: Note: Deleting unreachable code [255] */
}


/*:906*/
Static Void hyphenate()
{
  /*901:*/
  char i, j, l;
  halfword q, r, s, bchar;
  /*:901*/
  /*912:*/
  halfword majortail, minortail;
  ASCIIcode c;
  char cloc;
  long rcount;
  halfword hyfnode;
  /*:912*/
  /*922:*/
  triepointer z;
  long v;
  /*:922*/
  /*929:*/
  hyphpointer h;
  strnumber k;
  poolpointer u;
  char FORLIM;

  /*:929*/
  FORLIM = hn;
  /*923:*/
  for (j = 0; j <= FORLIM; j++)
    hyf[j] = 0;
  /*930:*/
  h = hc[1];
  hn++;
  hc[hn] = curlang;
  FORLIM = hn;
  for (j = 2; j <= FORLIM; j++)
    h = (h + h + hc[j]) % 307;
  while (true) {   /*931:*/
    k = hyphword[h];
    if (k == 0)
      goto _L45;
    if (strstart[k+1] - strstart[k] < hn)
      goto _L45;
    if (strstart[k+1] - strstart[k] == hn) {
      j = 1;
      u = strstart[k];
      do {   /*932:*/
	if (strpool[u] < hc[j])
	  goto _L45;
	if (strpool[u] > hc[j])
	  goto _L30;
	j++;
	u++;
      } while (j <= hn);
      s = hyphlist[h];
      while (s != 0) {
	hyf[mem[s - memmin].hh.UU.lh] = 1;
	s = mem[s - memmin].hh.rh;
      }  /*:932*/
      hn--;
      goto _L40;
    }
_L30:   /*:931*/
    if (h > 0)
      h--;
    else
      h = 307;
  }
_L45:
  hn--;   /*:930*/
  if (trie[curlang+1].UU.U2.b1 != curlang)
    goto _L10;
  hc[0] = 0;
  hc[hn+1] = 0;
  hc[hn+2] = 256;
  FORLIM = hn - rhyf + 1;
  for (j = 0; j <= FORLIM; j++) {
    z = trie[curlang+1].rh + hc[j];
    l = j;
    while (hc[l] == trie[z].UU.U2.b1) {
      if (trie[z].UU.U2.b0 != 0) {   /*924:*/
	v = trie[z].UU.U2.b0;
	do {
	  v += opstart[curlang];
	  i = l - hyfdistance[v-1];
	  if (hyfnum[v-1] > hyf[i])
	    hyf[i] = hyfnum[v-1];
	  v = hyfnext[v-1];
	} while (v != 0);
      }
      /*:924*/
      l++;
      z = trie[z].rh + hc[l];
    }
  }
_L40:
  FORLIM = lhyf;
  for (j = 0; j <= FORLIM - 1; j++)
    hyf[j] = 0;
  FORLIM = rhyf;
  for (j = 0; j <= FORLIM - 1; j++)
    hyf[hn - j] = 0;   /*:923*/
  FORLIM = hn - rhyf;
  /*902:*/
  for (j = lhyf; j <= FORLIM; j++) {
    if (hyf[j] & 1)
      goto _L41;
  }
  goto _L10;
_L41:   /*:902*/
  /*903:*/
  q = mem[hb - memmin].hh.rh;
  mem[hb - memmin].hh.rh = 0;
  r = mem[ha - memmin].hh.rh;
  mem[ha - memmin].hh.rh = 0;
  bchar = hyfbchar;
  if (ha >= himemmin) {
    if (mem[ha - memmin].hh.UU.U2.b0 != hf)
      goto _L42;
    initlist = ha;
    initlig = false;
    hu[0] = mem[ha - memmin].hh.UU.U2.b1;
  } else if (mem[ha - memmin].hh.UU.U2.b0 == 6) {
    if (mem[ha - memmin + 1].hh.UU.U2.b0 != hf)
      goto _L42;
    initlist = mem[ha - memmin + 1].hh.rh;
    initlig = true;
    initlft = (mem[ha - memmin].hh.UU.U2.b1 > 1);
    hu[0] = mem[ha - memmin + 1].hh.UU.U2.b1;
    if (initlist == 0) {
      if (initlft) {
	hu[0] = 256;
	initlig = false;
      }
    }
    freenode(ha, 2);
  } else {
    if (r < himemmin) {
      if (mem[r - memmin].hh.UU.U2.b0 == 6) {
	if (mem[r - memmin].hh.UU.U2.b1 > 1)
	  goto _L42;
      }
    }
    j = 1;
    s = ha;
    initlist = 0;
    goto _L50;
  }
  s = curp;
  while (mem[s - memmin].hh.rh != ha)
    s = mem[s - memmin].hh.rh;
  j = 0;
  goto _L50;
_L42:
  s = ha;
  j = 0;
  hu[0] = 256;
  initlig = false;
  initlist = 0;
_L50:
  flushnodelist(r);
  /*913:*/
  do {
    l = j;
    j = reconstitute(j, hn, bchar, (int)hyfchar) + 1;
    if (hyphenpassed == 0) {
      mem[s - memmin].hh.rh = mem[29996 - memmin].hh.rh;
      while (mem[s - memmin].hh.rh > 0)
	s = mem[s - memmin].hh.rh;
      if (hyf[j-1] & 1) {
	l = j;
	hyphenpassed = j - 1;
	mem[29996 - memmin].hh.rh = 0;
      }
    }
    if (hyphenpassed > 0) {   /*914:*/
      do {
	r = getnode(2L);
	mem[r - memmin].hh.rh = mem[29996 - memmin].hh.rh;
	mem[r - memmin].hh.UU.U2.b0 = 7;
	majortail = r;
	rcount = 0;
	while (mem[majortail - memmin].hh.rh > 0) {
	  majortail = mem[majortail - memmin].hh.rh;
	  rcount++;
	}
	i = hyphenpassed;
	hyf[i] = 0;   /*915:*/
	minortail = 0;
	mem[r - memmin + 1].hh.UU.lh = 0;
	hyfnode = newcharacter(hf, (int)hyfchar);
	if (hyfnode != 0) {
	  i++;
	  c = hu[i];
	  hu[i] = hyfchar;
	  mem[hyfnode - memmin].hh.rh = avail;
	  avail = hyfnode;   /*dynused:=dynused-1;*/
	}
	while (l <= i) {
	  l = reconstitute(l, i, fontbchar[hf], 256) + 1;
	  if (mem[29996 - memmin].hh.rh <= 0)
	    continue;
	  if (minortail == 0)
	    mem[r - memmin + 1].hh.UU.lh = mem[29996 - memmin].hh.rh;
	  else
	    mem[minortail - memmin].hh.rh = mem[29996 - memmin].hh.rh;
	  minortail = mem[29996 - memmin].hh.rh;
	  while (mem[minortail - memmin].hh.rh > 0)
	    minortail = mem[minortail - memmin].hh.rh;
	}
	if (hyfnode != 0) {
	  hu[i] = c;
	  l = i;
	  i--;
	}  /*:915*/
	/*916:*/
	minortail = 0;
	mem[r - memmin + 1].hh.rh = 0;
	cloc = 0;
	if (bcharlabel[hf] != 0) {
	  l--;
	  c = hu[l];
	  cloc = l;
	  hu[l] = 256;
	}
	while (l < j) {
	  do {
	    l = reconstitute(l, hn, bchar, 256) + 1;
	    if (cloc > 0) {
	      hu[cloc] = c;
	      cloc = 0;
	    }
	    if (mem[29996 - memmin].hh.rh > 0) {
	      if (minortail == 0)
		mem[r - memmin + 1].hh.rh = mem[29996 - memmin].hh.rh;
	      else
		mem[minortail - memmin].hh.rh = mem[29996 - memmin].hh.rh;
	      minortail = mem[29996 - memmin].hh.rh;
	      while (mem[minortail - memmin].hh.rh > 0)
		minortail = mem[minortail - memmin].hh.rh;
	    }
	  } while (l < j);
	  while (l > j) {   /*917:*/
	    j = reconstitute(j, hn, bchar, 256) + 1;
	    mem[majortail - memmin].hh.rh = mem[29996 - memmin].hh.rh;
	    while (mem[majortail - memmin].hh.rh > 0) {
	      majortail = mem[majortail - memmin].hh.rh;
	      rcount++;
	    }
	  }
	  /*:917*/
	}  /*:916*/
	/*918:*/
	if (rcount > 127) {
	  mem[s - memmin].hh.rh = mem[r - memmin].hh.rh;
	  mem[r - memmin].hh.rh = 0;
	  flushnodelist(r);
	} else {
	  mem[s - memmin].hh.rh = r;
	  mem[r - memmin].hh.UU.U2.b1 = rcount;
	}
	s = majortail;   /*:918*/
	hyphenpassed = j - 1;
	mem[29996 - memmin].hh.rh = 0;   /*:914*/
      } while (hyf[j-1] & 1);
    }
  } while (j <= hn);
  mem[s - memmin].hh.rh = q;   /*:913*/
  /*:903*/
  flushlist(initlist);
_L10: ;
}


/*:895*/
/*942:*/
/*944:*/
Static quarterword newtrieop(d, n, v)
smallnumber d, n;
quarterword v;
{
  quarterword Result;
  short h;
  quarterword u;
  short l;

  h = abs(n + d * 313 + v * 361 + curlang * 1009) % (trieopsize + trieopsize) -
      trieopsize;
  while (true) {
    l = trieophash[h + trieopsize];
    if (l == 0) {
      if (trieopptr == trieopsize)
	overflow(949, (long)trieopsize);
      u = trieused[curlang];
      if (u == 255)
	overflow(950, 255L);
      trieopptr++;
      u++;
      trieused[curlang] = u;
      hyfdistance[trieopptr-1] = d;
      hyfnum[trieopptr-1] = n;
      hyfnext[trieopptr-1] = v;
      trieoplang[trieopptr-1] = curlang;
      trieophash[h + trieopsize] = trieopptr;
      trieopval[trieopptr-1] = u;
      Result = u;
      goto _L10;
    }
    if (hyfdistance[l-1] == d && hyfnum[l-1] == n && hyfnext[l-1] == v &&
	trieoplang[l-1] == curlang) {
      Result = trieopval[l-1];
      goto _L10;
    }
    if (h > -trieopsize)
      h--;
    else
      h = trieopsize;
  }
_L10:
  return Result;
}


/*:944*/
/*948:*/
Static triepointer trienode(p)
triepointer p;
{
  triepointer Result, h, q;

  h = abs(triec[p] + trieo[p] * 1009 + triel[p] * 2718 + trier[p] * 3142) %
      triesize;
  while (true) {
    q = triehash[h];
    if (q == 0) {
      triehash[h] = p;
      Result = p;
      goto _L10;
    }
    if (triec[q] == triec[p] && trieo[q] == trieo[p] &&
	triel[q] == triel[p] && trier[q] == trier[p]) {
      Result = q;
      goto _L10;
    }
    if (h > 0)
      h--;
    else
      h = triesize;
  }
_L10:
  return Result;
}


/*:948*/
/*949:*/
Static triepointer compresstrie(p)
triepointer p;
{
  if (p == 0)
    return 0;
  else {
    triel[p] = compresstrie(triel[p]);
    trier[p] = compresstrie(trier[p]);
    return (trienode(p));
  }
}


/*:949*/
/*953:*/
Static Void firstfit(p)
triepointer p;
{
  triepointer h, z, q;
  ASCIIcode c;
  triepointer l, r;
  short ll;

  c = triec[p];
  z = triemin[c];
  while (true) {
    h = z - c;
    /*954:*/
    if (triemax < h + 256) {   /*:954*/
      if (triesize <= h + 256)
	overflow(951, (long)triesize);
      do {
	triemax++;
	P_clrbits_B(trietaken, triemax - 1, 0, 3);
	trie[triemax].rh = triemax + 1;
	trie[triemax].UU.lh = triemax - 1;
      } while (triemax != h + 256);
    }
    if (P_getbits_UB(trietaken, h - 1, 0, 3))
      goto _L45;
    /*955:*/
    q = trier[p];
    while (q > 0) {
      if (trie[h + triec[q]].rh == 0)
	goto _L45;
      q = trier[q];
    }
    goto _L40;   /*:955*/
_L45:
    z = trie[z].rh;
  }
_L40:   /*956:*/
  P_putbits_UB(trietaken, h - 1, 1, 0, 3);
  triehash[p] = h;
  q = p;
  do {
    z = h + triec[q];
    l = trie[z].UU.lh;
    r = trie[z].rh;
    trie[r].UU.lh = l;
    trie[l].rh = r;
    trie[z].rh = 0;
    if (l < 256) {
      if (z < 256)
	ll = z;
      else
	ll = 256;
      do {
	triemin[l] = r;
	l++;
      } while (l != ll);
    }
    q = trier[q];   /*:956*/
  } while (q != 0);
}


/*:953*/
/*957:*/
Static Void triepack(p)
triepointer p;
{
  triepointer q;

  do {
    q = triel[p];
    if (q > 0 && triehash[q] == 0) {
      firstfit(q);
      triepack(q);
    }
    p = trier[p];
  } while (p != 0);
}


/*:957*/
/*959:*/
Static Void triefix(p)
triepointer p;
{
  triepointer q;
  ASCIIcode c;
  triepointer z;

  z = triehash[p];
  do {
    q = triel[p];
    c = triec[p];
    trie[z + c].rh = triehash[q];
    trie[z + c].UU.U2.b1 = c;
    trie[z + c].UU.U2.b0 = trieo[p];
    if (q > 0)
      triefix(q);
    p = trier[p];
  } while (p != 0);
}


/*:959*/
/*960:*/
Static Void newpatterns()
{
  char k, l;
  boolean digitsensed;
  quarterword v;
  triepointer p, q;
  boolean firstchild;
  ASCIIcode c;

  if (trienotready) {
    if (eqtb[5312].int_ <= 0)
      curlang = 0;
    else if (eqtb[5312].int_ > 255)
      curlang = 0;
    else
      curlang = eqtb[5312].int_;
    scanleftbrace();   /*961:*/
    k = 0;
    hyf[0] = 0;
    digitsensed = false;
    while (true) {
      getxtoken();
      switch (curcmd) {

      case 11:
      case 12:   /*962:*/
	if (digitsensed || curchr < 48 || curchr > 57) {
	  if (curchr == 46)
	    curchr = 0;
	  else {
	    curchr = eqtb[curchr+4238].hh.rh;
	    if (curchr == 0) {
	      printnl(262);
	      print(957L);
	      helpptr = 1;
	      helpline[0] = 956;
	      error();
	    }
	  }
	  if (k < 63) {
	    k++;
	    hc[k] = curchr;
	    hyf[k] = 0;
	    digitsensed = false;
	  }
	} else if (k < 63) {
	  hyf[k] = curchr - 48;
	  digitsensed = true;
	}  /*:962*/
	break;

      case 10:
      case 2:
	if (k > 0) {   /*963:*/
	  if (hc[1] == 0)
	    hyf[0] = 0;
	  if (hc[k] == 0)
	    hyf[k] = 0;
	  l = k;
	  v = 0;
	  while (true) {
	    if (hyf[l] != 0)
	      v = newtrieop(k - l, hyf[l], v);
	    if (l <= 0)
	      goto _L31;
	    l--;
	  }
_L31:   /*:965*/
	  q = 0;
	  hc[0] = curlang;
	  while (l <= k) {
	    c = hc[l];
	    l++;
	    p = triel[q];
	    firstchild = true;
	    while (p > 0 && c > triec[p]) {
	      q = p;
	      p = trier[q];
	      firstchild = false;
	    }
	    if (p == 0 || c < triec[p]) {   /*964:*/
	      if (trieptr == triesize)
		overflow(951, (long)triesize);
	      trieptr++;
	      trier[trieptr] = p;
	      p = trieptr;
	      triel[p] = 0;
	      if (firstchild)
		triel[q] = p;
	      else
		trier[q] = p;
	      triec[p] = c;
	      trieo[p] = 0;
	    }
	    /*:964*/
	    q = p;
	  }
	  if (trieo[q] != 0) {
	    printnl(262);
	    print(958L);
	    helpptr = 1;
	    helpline[0] = 956;
	    error();
	  }
	  trieo[q] = v;
	}
	/*965:*/
	/*:963*/
	if (curcmd == 2)
	  goto _L30;
	k = 0;
	hyf[0] = 0;
	digitsensed = false;
	break;

      default:
	printnl(262);
	print(955L);
	printesc(953);
	helpptr = 1;
	helpline[0] = 956;
	error();
	break;
      }
    }
_L30:   /*:961*/
    return;
  }
  printnl(262);
  print(952L);
  printesc(953);
  helpptr = 1;
  helpline[0] = 954;
  error();
  mem[29988 - memmin].hh.rh = scantoks(false, false);
  flushlist(defref);
}


/*:960*/
/*966:*/
Static Void inittrie()
{   /*952:*/
  triepointer p;
  long j, k, t;
  triepointer r, s;
  twohalves h;
  long FORLIM;
  triepointer FORLIM1;

  /*945:*/
  opstart[0] = 0;
  for (j = 1; j <= 255; j++)
    opstart[j] = opstart[j-1] + trieused[j-1];
  FORLIM = trieopptr;
  for (j = 1; j <= FORLIM; j++)
    trieophash[j + trieopsize] = opstart[trieoplang[j-1]] + trieopval[j-1];
  FORLIM = trieopptr;
  for (j = 1; j <= FORLIM; j++) {
    while (trieophash[j + trieopsize] > j) {   /*:945*/
      k = trieophash[j + trieopsize];
      t = hyfdistance[k-1];
      hyfdistance[k-1] = hyfdistance[j-1];
      hyfdistance[j-1] = t;
      t = hyfnum[k-1];
      hyfnum[k-1] = hyfnum[j-1];
      hyfnum[j-1] = t;
      t = hyfnext[k-1];
      hyfnext[k-1] = hyfnext[j-1];
      hyfnext[j-1] = t;
      trieophash[j + trieopsize] = trieophash[k + trieopsize];
      trieophash[k + trieopsize] = k;
    }
  }
  for (p = 0; p <= triesize; p++)
    triehash[p] = 0;
  triel[0] = compresstrie(triel[0]);
  FORLIM1 = trieptr;
  for (p = 0; p <= FORLIM1; p++)
    triehash[p] = 0;
  for (p = 0; p <= 255; p++)
    triemin[p] = p + 1;
  trie[0].rh = 1;
  triemax = 0;   /*:952*/
  if (triel[0] != 0) {
    firstfit(triel[0]);
    triepack(triel[0]);
  }
  /*958:*/
  h.rh = 0;
  h.UU.U2.b0 = 0;
  h.UU.U2.b1 = 0;
  if (triel[0] == 0) {
    for (r = 0; r <= 256; r++)
      trie[r] = h;
    triemax = 256;
  } else {
    triefix(triel[0]);
    r = 0;
    do {
      s = trie[r].rh;
      trie[r] = h;
      r = s;
    } while (r <= triemax);
  }
  trie[0].UU.U2.b1 = 63;   /*:958*/
  trienotready = false;
}


/*:966*/
/*:942*/
Static Void linebreak(finalwidowpenalty)
long finalwidowpenalty;
{   /*:893*/
  /*862:*/
  boolean autobreaking;
  halfword prevp, q, r, s, prevs;
  internalfontnumber f;
  /*:862*/
  /*893:*/
  smallnumber j;
  uchar c;

  packbeginline = curlist.mlfield;
  /*816:*/
  mem[29997 - memmin].hh.rh = mem[curlist.headfield - memmin].hh.rh;
  if (curlist.tailfield >= himemmin) {
    mem[curlist.tailfield - memmin].hh.rh = newpenalty(10000L);
    curlist.tailfield = mem[curlist.tailfield - memmin].hh.rh;
  } else if (mem[curlist.tailfield - memmin].hh.UU.U2.b0 != 10) {
    mem[curlist.tailfield - memmin].hh.rh = newpenalty(10000L);
    curlist.tailfield = mem[curlist.tailfield - memmin].hh.rh;
  } else {
    mem[curlist.tailfield - memmin].hh.UU.U2.b0 = 12;
    deleteglueref(mem[curlist.tailfield - memmin + 1].hh.UU.lh);
    flushnodelist(mem[curlist.tailfield - memmin + 1].hh.rh);
    mem[curlist.tailfield - memmin + 1].int_ = 10000;
  }
  mem[curlist.tailfield - memmin].hh.rh = newparamglue(14);
  initcurlang = curlist.pgfield % 65536L;
  initlhyf = curlist.pgfield / 4194304L;
  initrhyf = (curlist.pgfield / 65536L) & 63;
  popnest();
  /*:816*/
  /*827:*/
  noshrinkerroryet = true;
  if (mem[eqtb[2888].hh.rh - memmin].hh.UU.U2.b1 != 0 &&
      mem[eqtb[2888].hh.rh - memmin + 3].int_ != 0)
    eqtb[2888].hh.rh = finiteshrink(eqtb[2888].hh.rh);
  if (mem[eqtb[2889].hh.rh - memmin].hh.UU.U2.b1 != 0 &&
      mem[eqtb[2889].hh.rh - memmin + 3].int_ != 0)
    eqtb[2889].hh.rh = finiteshrink(eqtb[2889].hh.rh);
  q = eqtb[2888].hh.rh;
  r = eqtb[2889].hh.rh;
  background[0] = mem[q - memmin + 1].int_ + mem[r - memmin + 1].int_;
  background[1] = 0;
  background[2] = 0;
  background[3] = 0;
  background[4] = 0;
  background[mem[q - memmin].hh.UU.U2.b0 + 1] = mem[q - memmin + 2].int_;
  background[mem[r - memmin].hh.UU.U2.b0 + 1] += mem[r - memmin + 2].int_;
  background[5] = mem[q - memmin + 3].int_ + mem[r - memmin + 3].int_;
  /*:827*/
  /*834:*/
  minimumdemerits = 1073741823L;
  minimaldemerits[3] = 1073741823L;
  minimaldemerits[2] = 1073741823L;
  minimaldemerits[1] = 1073741823L;
  minimaldemerits[0] = 1073741823L;
  /*:834*/
  /*848:*/
  if (eqtb[3411].hh.rh == 0) {
    if (eqtb[5846].int_ == 0) {
      lastspecialline = 0;
      secondwidth = eqtb[5832].int_;
      secondindent = 0;
    } else {
      lastspecialline = labs(eqtb[5303].int_);
      if (eqtb[5303].int_ < 0) {
	firstwidth = eqtb[5832].int_ - labs(eqtb[5846].int_);
	if (eqtb[5846].int_ >= 0)
	  firstindent = eqtb[5846].int_;
	else
	  firstindent = 0;
	secondwidth = eqtb[5832].int_;
	secondindent = 0;
      } else {
	firstwidth = eqtb[5832].int_;
	firstindent = 0;
	secondwidth = eqtb[5832].int_ - labs(eqtb[5846].int_);
	if (eqtb[5846].int_ >= 0)
	  secondindent = eqtb[5846].int_;
	else
	  secondindent = 0;
      }
    }
  } else {
    /*849:*/
    /*:849*/
    lastspecialline = mem[eqtb[3411].hh.rh - memmin].hh.UU.lh - 1;
    secondwidth = mem[eqtb[3411].hh.rh + (lastspecialline + 1) * 2 - memmin].int_;
    secondindent = mem[eqtb[3411].hh.rh + lastspecialline * 2 - memmin + 1].int_;
  }
  if (eqtb[5281].int_ == 0)
    easyline = lastspecialline;
  else {
    easyline = 65535L;
    /*:848*/
  }
  /*863:*/
  threshold = eqtb[5262].int_;
  if (threshold >= 0) {
    /*if eqtb[5295].int>0 then begin
begindiagnostic;printnl(933);end;*/
    secondpass = false;
    finalpass = false;
  } else {
    threshold = eqtb[5263].int_;
    secondpass = true;
    finalpass = (eqtb[5849].int_ <= 0);
    /*if eqtb[5295].int>0 then begindiagnostic;*/
  }
  while (true) {
    if (threshold > 10000)
      threshold = 10000;
    if (secondpass) {   /*891:*/
      if (trienotready)
	inittrie();
      curlang = initcurlang;
      lhyf = initlhyf;
      rhyf = initrhyf;
    }  /*:891*/
    /*864:*/
    q = getnode(3L);
    mem[q - memmin].hh.UU.U2.b0 = 0;
    mem[q - memmin].hh.UU.U2.b1 = 2;
    mem[q - memmin].hh.rh = 29993;
    mem[q - memmin + 1].hh.rh = 0;
    mem[q - memmin + 1].hh.UU.lh = curlist.pgfield + 1;
    mem[q - memmin + 2].int_ = 0;
    mem[29993 - memmin].hh.rh = q;
    activewidth[0] = background[0];
    activewidth[1] = background[1];
    activewidth[2] = background[2];
    activewidth[3] = background[3];
    activewidth[4] = background[4];
    activewidth[5] = background[5];
    passive = 0;
    printednode = 29997;
    passnumber = 0;
    fontinshortdisplay = 0;   /*:864*/
    curp = mem[29997 - memmin].hh.rh;
    autobreaking = true;
    prevp = curp;
    while (curp != 0 && mem[29993 - memmin].hh.rh != 29993) {   /*866:*/
      if (curp >= himemmin) {   /*867:*/
	prevp = curp;
	do {
	  f = mem[curp - memmin].hh.UU.U2.b0;
	  activewidth[0] += fontinfo[widthbase[f] +
		  fontinfo[charbase[f] + mem[curp - memmin].hh.UU.U2.b1].qqqq.
		    b0].int_;
/* p2c: tex.p, line 4151: 
 * Note: Line breaker spent 0.0 seconds, 5000 tries on line 16141 [251] */
	  curp = mem[curp - memmin].hh.rh;
	} while (curp >= himemmin);
      }  /*:867*/
      switch (mem[curp - memmin].hh.UU.U2.b0) {

      case 0:
      case 1:
      case 2:
	activewidth[0] += mem[curp - memmin + 1].int_;
	break;

      case 8:   /*1362:*/
	if (mem[curp - memmin].hh.UU.U2.b1 == 4) {
	  curlang = mem[curp - memmin + 1].hh.rh;
	  lhyf = mem[curp - memmin + 1].hh.UU.U2.b0;
	  rhyf = mem[curp - memmin + 1].hh.UU.U2.b1;
	}  /*:1362*/
	break;

      case 10:   /*868:*/
	if (autobreaking) {
	  if (prevp >= himemmin)
	    trybreak(0L, 0);
	  else if (mem[prevp - memmin].hh.UU.U2.b0 < 9)
	    trybreak(0L, 0);
	  else if (mem[prevp - memmin].hh.UU.U2.b0 == 11 &&
		   mem[prevp - memmin].hh.UU.U2.b1 != 1)
	    trybreak(0L, 0);
	}
	if (mem[mem[curp - memmin + 1].hh.UU.lh - memmin].hh.UU.U2.b1 != 0 &&
	    mem[mem[curp - memmin + 1].hh.UU.lh - memmin + 3].int_ != 0)
	  mem[curp - memmin + 1].hh.UU.lh = finiteshrink(
	      mem[curp - memmin + 1].hh.UU.lh);
	q = mem[curp - memmin + 1].hh.UU.lh;
	activewidth[0] += mem[q - memmin + 1].int_;
	activewidth[mem[q - memmin].hh.UU.U2.b0 + 1] += mem[q - memmin + 2].int_;
	activewidth[5] += mem[q - memmin + 3].int_;   /*:868*/
	if (secondpass && autobreaking) {   /*894:*/
	  prevs = curp;
	  s = mem[prevs - memmin].hh.rh;
	  if (s != 0) {   /*896:*/
	    while (true) {
	      if (s >= himemmin) {
		c = mem[s - memmin].hh.UU.U2.b1;
		hf = mem[s - memmin].hh.UU.U2.b0;
	      } else if (mem[s - memmin].hh.UU.U2.b0 == 6) {
		if (mem[s - memmin + 1].hh.rh == 0)
		  goto _L22;
		q = mem[s - memmin + 1].hh.rh;
		c = mem[q - memmin].hh.UU.U2.b1;
		hf = mem[q - memmin].hh.UU.U2.b0;
	      } else if (mem[s - memmin].hh.UU.U2.b0 == 11 &&
			 mem[s - memmin].hh.UU.U2.b1 == 0)
		goto _L22;
	      else if (mem[s - memmin].hh.UU.U2.b0 == 8) {   /*1363:*/
		if (mem[s - memmin].hh.UU.U2.b1 == 4) {   /*:1363*/
		  curlang = mem[s - memmin + 1].hh.rh;
		  lhyf = mem[s - memmin + 1].hh.UU.U2.b0;
		  rhyf = mem[s - memmin + 1].hh.UU.U2.b1;
		}
		goto _L22;
	      } else
		goto _L31;
	      if (eqtb[c+4238].hh.rh != 0) {
		if (eqtb[c+4238].hh.rh == c || eqtb[5300].int_ > 0)
		  goto _L32;
		else
		  goto _L31;
	      }
_L22:
	      prevs = s;
	      s = mem[prevs - memmin].hh.rh;
	    }
_L32:
	    hyfchar = hyphenchar[hf];
	    if (hyfchar < 0)
	      goto _L31;
	    if (hyfchar > 255)
	      goto _L31;
	    ha = prevs;   /*:896*/
	    if (lhyf + rhyf > 63)   /*897:*/
	      goto _L31;
	    hn = 0;
	    while (true) {
	      if (s >= himemmin) {
		if (mem[s - memmin].hh.UU.U2.b0 != hf)
		  goto _L33;
		hyfbchar = mem[s - memmin].hh.UU.U2.b1;
		c = hyfbchar;
		if (eqtb[c+4238].hh.rh == 0)
		  goto _L33;
		if (hn == 63)
		  goto _L33;
		hb = s;
		hn++;
		hu[hn] = c;
		hc[hn] = eqtb[c+4238].hh.rh;
		hyfbchar = 256;
	      } else if (mem[s - memmin].hh.UU.U2.b0 == 6) {   /*898:*/
		if (mem[s - memmin + 1].hh.UU.U2.b0 != hf)
		  goto _L33;
		j = hn;
		q = mem[s - memmin + 1].hh.rh;
		if (q > 0)
		  hyfbchar = mem[q - memmin].hh.UU.U2.b1;
		while (q > 0) {
		  c = mem[q - memmin].hh.UU.U2.b1;
		  if (eqtb[c+4238].hh.rh == 0)
		    goto _L33;
		  if (j == 63)
		    goto _L33;
		  j++;
		  hu[j] = c;
		  hc[j] = eqtb[c+4238].hh.rh;
		  q = mem[q - memmin].hh.rh;
		}
		hb = s;
		hn = j;
		if (mem[s - memmin].hh.UU.U2.b1 & 1)
		  hyfbchar = fontbchar[hf];
		else
		  hyfbchar = 256;
	      }
	      /*:898*/
	      else if (mem[s - memmin].hh.UU.U2.b0 == 11 &&
		       mem[s - memmin].hh.UU.U2.b1 == 0) {
		hb = s;
		hyfbchar = fontbchar[hf];
	      } else
		goto _L33;
	      s = mem[s - memmin].hh.rh;
	    }
_L33:   /*:897*/
	    /*899:*/
	    if (hn < lhyf + rhyf)
	      goto _L31;
	    while (true) {
	      if (s < himemmin) {
		switch (mem[s - memmin].hh.UU.U2.b0) {

		case 6:
		  /* blank case */
		  break;

		case 11:
		  if (mem[s - memmin].hh.UU.U2.b1 != 0)
		    goto _L34;
		  break;

		case 8:
		case 10:
		case 12:
		case 3:
		case 5:
		case 4:
		  goto _L34;
		  break;

		default:
		  goto _L31;
		  break;
		}
	      }
	      s = mem[s - memmin].hh.rh;
	    }
_L34:   /*:899*/
	    hyphenate();
	  }
_L31: ;
	}
	/*:894*/
	break;

      case 11:
	if (mem[curp - memmin].hh.UU.U2.b1 == 1) {
	  if (mem[curp - memmin].hh.rh < himemmin && autobreaking) {
	    if (mem[mem[curp - memmin].hh.rh - memmin].hh.UU.U2.b0 == 10)
	      trybreak(0L, 0);
	  }
	  activewidth[0] += mem[curp - memmin + 1].int_;
	} else
	  activewidth[0] += mem[curp - memmin + 1].int_;
	break;

      case 6:
	f = mem[curp - memmin + 1].hh.UU.U2.b0;
	activewidth[0] +=
	  fontinfo[widthbase[f] +
		   fontinfo[charbase[f] + mem[curp - memmin + 1].hh.UU.U2.b1].qqqq.
		   b0].int_;
/* p2c: tex.p, line 4151: 
 * Note: Line breaker spent 0.0 seconds, 5000 tries on line 16333 [251] */
	break;

      case 7:   /*869:*/
	s = mem[curp - memmin + 1].hh.UU.lh;
	discwidth = 0;
	if (s == 0)
	  trybreak(eqtb[5266].int_, 1);
	else {
	  do {   /*870:*/
	    if (s >= himemmin) {
	      f = mem[s - memmin].hh.UU.U2.b0;
	      discwidth += fontinfo[widthbase[f] +
		      fontinfo[charbase[f] + mem[s - memmin].hh.UU.U2.b1].qqqq.b0].
		  int_;
/* p2c: tex.p, line 4151: 
 * Note: Line breaker spent 0.0 seconds, 5000 tries on line 16349 [251] */
	    } else {
	      switch (mem[s - memmin].hh.UU.U2.b0) {   /*:870*/

	      case 6:
		f = mem[s - memmin + 1].hh.UU.U2.b0;
		discwidth += fontinfo[widthbase[f] +
				      fontinfo[charbase[f] + mem[s - memmin + 1].hh.
						 UU.U2.b1].qqqq.b0].int_;
/* p2c: tex.p, line 4151: 
 * Note: Line breaker spent 0.0 seconds, 5000 tries on line 16359 [251] */
		break;

	      case 0:
	      case 1:
	      case 2:
	      case 11:
		discwidth += mem[s - memmin + 1].int_;
		break;

	      default:
		confusion(937);
		break;
	      }
	    }
	    s = mem[s - memmin].hh.rh;
	  } while (s != 0);
	  activewidth[0] += discwidth;
	  trybreak(eqtb[5265].int_, 1);
	  activewidth[0] -= discwidth;
	}
	r = mem[curp - memmin].hh.UU.U2.b1;
	s = mem[curp - memmin].hh.rh;
	while (r > 0) {   /*871:*/
	  if (s >= himemmin) {
	    f = mem[s - memmin].hh.UU.U2.b0;
	    activewidth[0] += fontinfo[widthbase[f] +
		    fontinfo[charbase[f] + mem[s - memmin].hh.UU.U2.b1].qqqq.b0].int_;
/* p2c: tex.p, line 4151: 
 * Note: Line breaker spent 0.0 seconds, 5000 tries on line 16388 [251] */
	  } else {
	    switch (mem[s - memmin].hh.UU.U2.b0) {   /*:871*/

	    case 6:
	      f = mem[s - memmin + 1].hh.UU.U2.b0;
	      activewidth[0] += fontinfo[widthbase[f] + fontinfo[charbase[f] +
			      mem[s - memmin + 1].hh.UU.U2.b1].qqqq.b0].int_;
/* p2c: tex.p, line 4151: 
 * Note: Line breaker spent 0.0 seconds, 5000 tries on line 16397 [251] */
	      break;

	    case 0:
	    case 1:
	    case 2:
	    case 11:
	      activewidth[0] += mem[s - memmin + 1].int_;
	      break;

	    default:
	      confusion(938);
	      break;
	    }
	  }
	  r--;
	  s = mem[s - memmin].hh.rh;
	}
	prevp = curp;
	curp = s;
	goto _L35;
	break;
	/*:869*/

      case 9:
	autobreaking = (mem[curp - memmin].hh.UU.U2.b1 == 1);
	if (mem[curp - memmin].hh.rh < himemmin && autobreaking) {
	  if (mem[mem[curp - memmin].hh.rh - memmin].hh.UU.U2.b0 == 10)
	    trybreak(0L, 0);
	}
	activewidth[0] += mem[curp - memmin + 1].int_;
	break;

      case 12:
	trybreak(mem[curp - memmin + 1].int_, 0);
	break;

      case 4:
      case 3:
      case 5:
	/* blank case */
	break;

      default:
	confusion(936);
	break;
      }
      prevp = curp;
      curp = mem[curp - memmin].hh.rh;
_L35: ;
    }  /*:866*/
    if (curp == 0) {   /*873:*/
      trybreak(-10000L, 1);
      if (mem[29993 - memmin].hh.rh != 29993) {   /*874:*/
	r = mem[29993 - memmin].hh.rh;
	fewestdemerits = 1073741823L;
	do {
	  if (mem[r - memmin].hh.UU.U2.b0 != 2) {
	    if (mem[r - memmin + 2].int_ < fewestdemerits) {
	      fewestdemerits = mem[r - memmin + 2].int_;
	      bestbet = r;
	    }
	  }
	  r = mem[r - memmin].hh.rh;
	} while (r != 29993);
	bestline = mem[bestbet - memmin + 1].hh.UU.lh;   /*:874*/
	if (eqtb[5281].int_ == 0)   /*875:*/
	  goto _L30;
	r = mem[29993 - memmin].hh.rh;
	actuallooseness = 0;
	do {
	  if (mem[r - memmin].hh.UU.U2.b0 != 2) {
	    linediff = mem[r - memmin + 1].hh.UU.lh - bestline;
	    if (linediff < actuallooseness && eqtb[5281].int_ <= linediff ||
		linediff > actuallooseness && eqtb[5281].int_ >= linediff) {
	      bestbet = r;
	      actuallooseness = linediff;
	      fewestdemerits = mem[r - memmin + 2].int_;
	    } else if (linediff == actuallooseness &&
		       mem[r - memmin + 2].int_ < fewestdemerits) {
	      bestbet = r;
	      fewestdemerits = mem[r - memmin + 2].int_;
	    }
	  }
	  r = mem[r - memmin].hh.rh;
	} while (r != 29993);
	bestline = mem[bestbet - memmin + 1].hh.UU.lh;   /*:875*/
	if (actuallooseness == eqtb[5281].int_ || finalpass)
	  goto _L30;
      }
    }
    /*:873*/
    /*865:*/
    q = mem[29993 - memmin].hh.rh;
    while (q != 29993) {
      curp = mem[q - memmin].hh.rh;
      if (mem[q - memmin].hh.UU.U2.b0 == 2)
	freenode(q, 7);
      else
	freenode(q, 3);
      q = curp;
    }
    q = passive;
    while (q != 0) {
      curp = mem[q - memmin].hh.rh;
      freenode(q, 2);
      q = curp;
    }  /*:865*/
    if (!secondpass) {  /*if eqtb[5295].int>0 then printnl(934);*/
      threshold = eqtb[5263].int_;
      secondpass = true;
      finalpass = (eqtb[5849].int_ <= 0);
    } else {
      background[1] += eqtb[5849].int_;
      finalpass = true;
    }
  }
  /*if eqtb[5295].int>0 then printnl(935);*/
_L30:   /*:863*/
  /*if eqtb[5295].int>0 then begin enddiagnostic(true);
normalizeselector;end;*/
  /*876:*/
  /*:876*/
  postlinebreak(finalwidowpenalty);
  /*865:*/
  q = mem[29993 - memmin].hh.rh;
  while (q != 29993) {
    curp = mem[q - memmin].hh.rh;
    if (mem[q - memmin].hh.UU.U2.b0 == 2)
      freenode(q, 7);
    else
      freenode(q, 3);
    q = curp;
  }
  q = passive;
  while (q != 0) {   /*:865*/
    curp = mem[q - memmin].hh.rh;
    freenode(q, 2);
    q = curp;
  }
  packbeginline = 0;
}


/*:815*/
/*934:*/
Static Void newhyphexceptions()
{
  char n = 0;
  char j;
  hyphpointer h;
  strnumber k;
  halfword p = 0;
  halfword q;
  strnumber s, t;
  poolpointer u, v;

  scanleftbrace();
  if (eqtb[5312].int_ <= 0)
    curlang = 0;
  else if (eqtb[5312].int_ > 255)
    curlang = 0;
  else {
    curlang = eqtb[5312].int_;
    /*935:*/
  }
  while (true) {   /*:935*/
    getxtoken();
_L21:
    switch (curcmd) {

    case 11:
    case 12:
    case 68:   /*937:*/
      if (curchr == 45) {   /*938:*/
	if (n < 63) {
	  q = getavail();
	  mem[q - memmin].hh.rh = p;
	  mem[q - memmin].hh.UU.lh = n;
	  p = q;
	}
      }
      /*:938*/
      else {
	if (eqtb[curchr+4238].hh.rh == 0) {
	  printnl(262);
	  print(945L);
	  helpptr = 2;
	  helpline[1] = 946;
	  helpline[0] = 947;
	  error();
	} else if (n < 63) {
	  n++;
	  hc[n] = eqtb[curchr+4238].hh.rh;
	}
      }
      break;

    /*:937*/
    case 16:
      scancharnum();
      curchr = curval;
      curcmd = 68;
      goto _L21;
      break;

    case 10:
    case 2:   /*936:*/
      if (n > 1) {   /*939:*/
	n++;
	hc[n] = curlang;
	if (poolptr + n > poolsize)
	  overflow(257, (long)(poolsize - initpoolptr));
	h = 0;
	for (j = 1; j <= n; j++) {
	  h = (h + h + hc[j]) % 307;
	  strpool[poolptr] = hc[j];
	  poolptr++;
	}
	s = makestring();
	/*940:*/
	if (hyphcount == 307)
	  overflow(948, 307L);
	hyphcount++;
	while (hyphword[h] != 0) {   /*941:*/
	  k = hyphword[h];
	  if (strstart[k+1] - strstart[k] < strstart[s+1] - strstart[s])
	    goto _L40;
	  if (strstart[k+1] - strstart[k] > strstart[s+1] - strstart[s])
	    goto _L45;
	  u = strstart[k];
	  v = strstart[s];
	  do {
	    if (strpool[u] < strpool[v])
	      goto _L40;
	    if (strpool[u] > strpool[v])
	      goto _L45;
	    u++;
	    v++;
	  } while (u != strstart[k+1]);
_L40:
	  q = hyphlist[h];
	  hyphlist[h] = p;
	  p = q;
	  t = hyphword[h];
	  hyphword[h] = s;
	  s = t;
_L45:   /*:941*/
	  if (h > 0)
	    h--;
	  else
	    h = 307;
	}
	hyphword[h] = s;
	hyphlist[h] = p;   /*:940*/
      }
      /*:939*/
      if (curcmd == 2)
	goto _L10;
      n = 0;
      p = 0;
      break;

    default:
      printnl(262);
      print(680L);
      printesc(941);
      print(942L);
      helpptr = 2;
      helpline[1] = 943;
      helpline[0] = 944;
      error();   /*:936*/
      break;
    }
  }
_L10: ;
}


/*:934*/
/*968:*/
Static halfword prunepagetop(p)
halfword p;
{
  halfword prevp = 29997;
  halfword q;

  mem[29997 - memmin].hh.rh = p;
  while (p != 0) {
    switch (mem[p - memmin].hh.UU.U2.b0) {

    case 0:
    case 1:
    case 2:   /*969:*/
      q = newskipparam(10);
      mem[prevp - memmin].hh.rh = q;
      mem[q - memmin].hh.rh = p;
      if (mem[tempptr - memmin + 1].int_ > mem[p - memmin + 3].int_)
	mem[tempptr - memmin + 1].int_ -= mem[p - memmin + 3].int_;
      else
	mem[tempptr - memmin + 1].int_ = 0;
      p = 0;
      break;
      /*:969*/

    case 8:
    case 4:
    case 3:
      prevp = p;
      p = mem[prevp - memmin].hh.rh;
      break;

    case 10:
    case 11:
    case 12:
      q = p;
      p = mem[q - memmin].hh.rh;
      mem[q - memmin].hh.rh = 0;
      mem[prevp - memmin].hh.rh = p;
      flushnodelist(q);
      break;

    default:
      confusion(959);
      break;
    }
  }
  return (mem[29997 - memmin].hh.rh);
}


/*:968*/
/*970:*/
Static halfword vertbreak(p, h, d)
halfword p;
scaled h, d;
{
  halfword prevp = p;
  halfword q, r;
  long pi, b;
  long leastcost = 1073741823L;
  halfword bestplace;
  scaled prevdp = 0;
  smallnumber t;

  activewidth[0] = 0;
  activewidth[1] = 0;
  activewidth[2] = 0;
  activewidth[3] = 0;
  activewidth[4] = 0;
  activewidth[5] = 0;
  while (true) {   /*972:*/
    if (p == 0)
      pi = -10000;
    else {
      switch (mem[p - memmin].hh.UU.U2.b0) {

      case 0:
      case 1:
      case 2:
	activewidth[0] += prevdp + mem[p - memmin + 3].int_;
	prevdp = mem[p - memmin + 2].int_;
	goto _L45;
	break;

      case 8:   /*1365:*/
	goto _L45;   /*:1365*/
	break;

      case 10:
	if (mem[prevp - memmin].hh.UU.U2.b0 >= 9)
	  goto _L90;
	pi = 0;
	break;

      case 11:
	if (mem[p - memmin].hh.rh == 0)
	  t = 12;
	else
	  t = mem[mem[p - memmin].hh.rh - memmin].hh.UU.U2.b0;
	if (t != 10)
	  goto _L90;
	pi = 0;
	break;

      case 12:
	pi = mem[p - memmin + 1].int_;
	break;

      case 4:
      case 3:
	goto _L45;
	break;

      default:
	confusion(960);
	break;
      }/*:973*/
    }
    /*973:*/
    /*974:*/
    if (pi < 10000) {
      /*975:*/
      if (activewidth[0] < h) {
	if (activewidth[2] != 0 || activewidth[3] != 0 || activewidth[4] != 0)
	  b = 0;
	else
	  b = badness(h - activewidth[0], activewidth[1]);
      } else if (activewidth[0] - h > activewidth[5])
	b = 1073741823L;
      else
	b = badness(activewidth[0] - h, activewidth[5]);   /*:975*/
      if (b < 1073741823L) {
	if (pi <= -10000)
	  b = pi;
	else if (b < 10000)
	  b += pi;
	else
	  b = 100000L;
      }
      if (b <= leastcost) {
	bestplace = p;
	leastcost = b;
	bestheightplusdepth = activewidth[0] + prevdp;
      }
      if (b == 1073741823L || pi <= -10000)
	goto _L30;
    }  /*:974*/
    if (mem[p - memmin].hh.UU.U2.b0 < 10 || mem[p - memmin].hh.UU.U2.b0 > 11)
      goto _L45;
_L90:   /*976:*/
    if (mem[p - memmin].hh.UU.U2.b0 == 11)
      q = p;
    else {
      q = mem[p - memmin + 1].hh.UU.lh;
      activewidth[mem[q - memmin].hh.UU.U2.b0 + 1] += mem[q - memmin + 2].int_;
      activewidth[5] += mem[q - memmin + 3].int_;
      if (mem[q - memmin].hh.UU.U2.b1 != 0 && mem[q - memmin + 3].int_ != 0) {
	printnl(262);
	print(961L);
	helpptr = 4;
	helpline[3] = 962;
	helpline[2] = 963;
	helpline[1] = 964;
	helpline[0] = 922;
	error();
	r = newspec(q);
	mem[r - memmin].hh.UU.U2.b1 = 0;
	deleteglueref(q);
	mem[p - memmin + 1].hh.UU.lh = r;
	q = r;
      }
    }
    activewidth[0] += prevdp + mem[q - memmin + 1].int_;
    prevdp = 0;   /*:976*/
_L45:
    if (prevdp > d) {   /*:972*/
      activewidth[0] += prevdp - d;
      prevdp = d;
    }
    prevp = p;
    p = mem[prevp - memmin].hh.rh;
  }
_L30:
  return bestplace;
}


/*:970*/
/*977:*/
Static halfword vsplit(n, h)
eightbits n;
scaled h;
{
  halfword Result, v, p, q;

  v = eqtb[n+3677].hh.rh;
  if (curmark[3] != 0) {
    deletetokenref(curmark[3]);
    curmark[3] = 0;
    deletetokenref(curmark[4]);
    curmark[4] = 0;
  }
  /*978:*/
  if (v == 0) {
    Result = 0;
    goto _L10;
  }
  if (mem[v - memmin].hh.UU.U2.b0 != 1) {
    printnl(262);
    print(338L);
    printesc(965);
    print(966L);
    printesc(967);
    helpptr = 2;
    helpline[1] = 968;
    helpline[0] = 969;
    error();
    Result = 0;
    goto _L10;
  }  /*:978*/
  q = vertbreak(mem[v - memmin + 5].hh.rh, h, eqtb[5835].int_);   /*979:*/
  p = mem[v - memmin + 5].hh.rh;
  if (p == q)
    mem[v - memmin + 5].hh.rh = 0;
  else {
    while (true) {
      if (mem[p - memmin].hh.UU.U2.b0 == 4) {
	if (curmark[3] == 0) {
	  curmark[3] = mem[p - memmin + 1].int_;
	  curmark[4] = curmark[3];
	  mem[curmark[3] - memmin].hh.UU.lh += 2;
	} else {
	  deletetokenref(curmark[4]);
	  curmark[4] = mem[p - memmin + 1].int_;
	  mem[curmark[4] - memmin].hh.UU.lh++;
	}
      }
      if (mem[p - memmin].hh.rh == q) {
	mem[p - memmin].hh.rh = 0;
	goto _L30;
      }
      p = mem[p - memmin].hh.rh;
    }
  }
_L30:   /*:979*/
  q = prunepagetop(q);
  p = mem[v - memmin + 5].hh.rh;
  freenode(v, 7);
  if (q == 0)
    eqtb[n+3677].hh.rh = 0;
  else
    eqtb[n+3677].hh.rh = vpackage(q, 0L, 1, 1073741823L);
  Result = vpackage(p, h, 0, eqtb[5835].int_);
_L10:
  return Result;
}


/*:977*/
/*985:*/
Static Void printtotals()
{
  printscaled(pagesofar[1]);
  if (pagesofar[2] != 0) {
    print(312L);
    printscaled(pagesofar[2]);
    print(338L);
  }
  if (pagesofar[3] != 0) {
    print(312L);
    printscaled(pagesofar[3]);
    print(311L);
  }
  if (pagesofar[4] != 0) {
    print(312L);
    printscaled(pagesofar[4]);
    print(978L);
  }
  if (pagesofar[5] != 0) {
    print(312L);
    printscaled(pagesofar[5]);
    print(979L);
  }
  if (pagesofar[6] != 0) {
    print(313L);
    printscaled(pagesofar[6]);
  }
}


/*:985*/
/*987:*/
Static Void freezepagespecs(s)
smallnumber s;
{
  pagecontents = s;
  pagesofar[0] = eqtb[5833].int_;
  pagemaxdepth = eqtb[5834].int_;
  pagesofar[7] = 0;
  pagesofar[1] = 0;
  pagesofar[2] = 0;
  pagesofar[3] = 0;
  pagesofar[4] = 0;
  pagesofar[5] = 0;
  pagesofar[6] = 0;
  leastpagecost = 1073741823L;
  /*if eqtb[5296].int>0 then begin begindiagnostic;printnl(987);
printscaled(pagesofar[0]);print(988);printscaled(pagemaxdepth);
enddiagnostic(false);end;*/
}


/*:987*/
/*992:*/
Static Void boxerror(n)
eightbits n;
{
  error();
  begindiagnostic();
  printnl(836);
  showbox(eqtb[n+3677].hh.rh);
  enddiagnostic(true);
  flushnodelist(eqtb[n+3677].hh.rh);
  eqtb[n+3677].hh.rh = 0;
}


/*:992*/
/*993:*/
Static Void ensurevbox(n)
eightbits n;
{
  halfword p;

  p = eqtb[n+3677].hh.rh;
  if (p == 0)
    return;
  if (mem[p - memmin].hh.UU.U2.b0 != 0)
    return;
  printnl(262);
  print(989L);
  helpptr = 3;
  helpline[2] = 990;
  helpline[1] = 991;
  helpline[0] = 992;
  boxerror(n);
}


/*:993*/
/*994:*/
/*1012:*/
Static Void fireup(c)
halfword c;
{   /*1013:*/
  halfword p;
  halfword q = 29996;
  halfword r, s;
  halfword prevp = 29998;
  uchar n;
  boolean wait;
  long savevbadness;
  scaled savevfuzz;
  halfword savesplittopskip;

  if (mem[bestpagebreak - memmin].hh.UU.U2.b0 == 12) {
    geqworddefine(5302, mem[bestpagebreak - memmin + 1].int_);
    mem[bestpagebreak - memmin + 1].int_ = 10000;
  } else
    geqworddefine(5302, 10000L);
  /*:1013*/
  if (curmark[2] != 0) {
    if (curmark[0] != 0)
      deletetokenref(curmark[0]);
    curmark[0] = curmark[2];
    mem[curmark[0] - memmin].hh.UU.lh++;
    deletetokenref(curmark[1]);
    curmark[1] = 0;
  }
  /*1014:*/
  if (c == bestpagebreak)
    bestpagebreak = 0;
  /*1015:*/
  if (eqtb[3932].hh.rh != 0) {
    printnl(262);
    print(338L);
    printesc(409);
    print(1003L);
    helpptr = 2;
    helpline[1] = 1004;
    helpline[0] = 992;
    boxerror(255);
  }  /*:1015*/
  insertpenalties = 0;
  savesplittopskip = eqtb[2891].hh.rh;
  if (eqtb[5315].int_ <= 0) {   /*1018:*/
    r = mem[30000 - memmin].hh.rh;
    while (r != 30000) {
      if (mem[r - memmin + 2].hh.UU.lh != 0) {
	n = mem[r - memmin].hh.UU.U2.b1;
	ensurevbox(n);
	if (eqtb[n+3677].hh.rh == 0)
	  eqtb[n+3677].hh.rh = newnullbox();
	p = eqtb[n+3677].hh.rh + 5;
	while (mem[p - memmin].hh.rh != 0)
	  p = mem[p - memmin].hh.rh;
	mem[r - memmin + 2].hh.rh = p;
      }
      r = mem[r - memmin].hh.rh;
    }
  }
  /*:1018*/
  mem[q - memmin].hh.rh = 0;
  p = mem[prevp - memmin].hh.rh;
  while (p != bestpagebreak) {
    if (mem[p - memmin].hh.UU.U2.b0 == 3) {
      if (eqtb[5315].int_ <= 0) {   /*1020:*/
	r = mem[30000 - memmin].hh.rh;
	while (mem[r - memmin].hh.UU.U2.b1 != mem[p - memmin].hh.UU.U2.b1)
	  r = mem[r - memmin].hh.rh;
	if (mem[r - memmin + 2].hh.UU.lh == 0)
	  wait = true;
	else {
	  wait = false;
	  s = mem[r - memmin + 2].hh.rh;
	  mem[s - memmin].hh.rh = mem[p - memmin + 4].hh.UU.lh;
	  if (mem[r - memmin + 2].hh.UU.lh == p) {   /*1021:*/
	    if (mem[r - memmin].hh.UU.U2.b0 == 1) {
	      if (mem[r - memmin + 1].hh.UU.lh == p &&
		  mem[r - memmin + 1].hh.rh != 0) {
		while (mem[s - memmin].hh.rh != mem[r - memmin + 1].hh.rh)
		  s = mem[s - memmin].hh.rh;
		mem[s - memmin].hh.rh = 0;
		eqtb[2891].hh.rh = mem[p - memmin + 4].hh.rh;
		mem[p - memmin + 4].hh.UU.lh = prunepagetop(
		    mem[r - memmin + 1].hh.rh);
		if (mem[p - memmin + 4].hh.UU.lh != 0) {
		  tempptr = vpackage(mem[p - memmin + 4].hh.UU.lh, 0L, 1,
				     1073741823L);
		  mem[p - memmin + 3].int_ = mem[tempptr - memmin + 3].int_ +
					     mem[tempptr - memmin + 2].int_;
		  freenode(tempptr, 7);
		  wait = true;
		}
	      }
	    }
	    mem[r - memmin + 2].hh.UU.lh = 0;
	    n = mem[r - memmin].hh.UU.U2.b1;
	    tempptr = mem[eqtb[n+3677].hh.rh - memmin + 5].hh.rh;
	    freenode(eqtb[n+3677].hh.rh, 7);
	    eqtb[n+3677].hh.rh = vpackage(tempptr, 0L, 1, 1073741823L);
	  }
	  /*:1021*/
	  else {
	    while (mem[s - memmin].hh.rh != 0)
	      s = mem[s - memmin].hh.rh;
	    mem[r - memmin + 2].hh.rh = s;
	  }
	}
	/*1022:*/
	mem[prevp - memmin].hh.rh = mem[p - memmin].hh.rh;
	mem[p - memmin].hh.rh = 0;
	if (wait) {
	  mem[q - memmin].hh.rh = p;
	  q = p;
	  insertpenalties++;
	} else {
	  deleteglueref(mem[p - memmin + 4].hh.rh);
	  freenode(p, 5);
	}
	p = prevp;   /*:1022*/
      }  /*:1020*/
    } else if (mem[p - memmin].hh.UU.U2.b0 == 4) {   /*1016:*/
      if (curmark[1] == 0) {
	curmark[1] = mem[p - memmin + 1].int_;
	mem[curmark[1] - memmin].hh.UU.lh++;
      }
      if (curmark[2] != 0)
	deletetokenref(curmark[2]);
      curmark[2] = mem[p - memmin + 1].int_;
      mem[curmark[2] - memmin].hh.UU.lh++;
    }
    prevp = p;
    p = mem[prevp - memmin].hh.rh;
  }
  eqtb[2891].hh.rh = savesplittopskip;
  /*1017:*/
  if (p != 0) {
    if (mem[29999 - memmin].hh.rh == 0) {
      if (nestptr == 0)
	curlist.tailfield = pagetail;
      else
	nest[0].tailfield = pagetail;
    }
    mem[pagetail - memmin].hh.rh = mem[29999 - memmin].hh.rh;
    mem[29999 - memmin].hh.rh = p;
    mem[prevp - memmin].hh.rh = 0;
  }
  savevbadness = eqtb[5289].int_;
  eqtb[5289].int_ = 10000;
  savevfuzz = eqtb[5838].int_;
  eqtb[5838].int_ = 1073741823L;
  eqtb[3932].hh.rh = vpackage(mem[29998 - memmin].hh.rh, bestsize, 0,
			      pagemaxdepth);
  eqtb[5289].int_ = savevbadness;
  eqtb[5838].int_ = savevfuzz;
  if (lastglue != 65535L)   /*991:*/
    deleteglueref(lastglue);
  pagecontents = 0;
  pagetail = 29998;
  mem[29998 - memmin].hh.rh = 0;
  lastglue = 65535L;
  lastpenalty = 0;
  lastkern = 0;
  pagesofar[7] = 0;
  pagemaxdepth = 0;   /*:991*/
  if (q != 29996) {   /*:1017*/
    mem[29998 - memmin].hh.rh = mem[29996 - memmin].hh.rh;
    pagetail = q;
  }
  /*1019:*/
  r = mem[30000 - memmin].hh.rh;
  while (r != 30000) {
    q = mem[r - memmin].hh.rh;
    freenode(r, 4);
    r = q;
  }
  mem[30000 - memmin].hh.rh = 30000;   /*:1019*/
  /*:1014*/
  if (curmark[0] != 0 && curmark[1] == 0) {
    curmark[1] = curmark[0];
    mem[curmark[0] - memmin].hh.UU.lh++;
  }
  if (eqtb[3412].hh.rh != 0) {
    if (deadcycles < eqtb[5302].int_) {   /*1024:*/
      outputactive = true;
      deadcycles++;
      pushnest();
      curlist.modefield = -1;
      curlist.auxfield.int_ = -65536000L;
      curlist.mlfield = -line;
      begintokenlist(eqtb[3412].hh.rh, 6);
      newsavelevel(8);
      normalparagraph();
      scanleftbrace();
      goto _L10;
    }
    /*:1024*/
    printnl(262);
    print(1005L);
    printint(deadcycles);
    print(1006L);
    helpptr = 3;
    helpline[2] = 1007;
    helpline[1] = 1008;
    helpline[0] = 1009;
    error();
  }
  /*1025:*/
  /*:1025*/
  /*1023:*/
  if (mem[29998 - memmin].hh.rh != 0) {
    if (mem[29999 - memmin].hh.rh == 0) {
      if (nestptr == 0)
	curlist.tailfield = pagetail;
      else
	nest[0].tailfield = pagetail;
    } else
      mem[pagetail - memmin].hh.rh = mem[29999 - memmin].hh.rh;
    mem[29999 - memmin].hh.rh = mem[29998 - memmin].hh.rh;
    mem[29998 - memmin].hh.rh = 0;
    pagetail = 29998;
  }
  shipout(eqtb[3932].hh.rh);
  eqtb[3932].hh.rh = 0;   /*:1023*/
_L10: ;

  /*:1016*/
}


/*:1012*/
Static Void buildpage()
{
  halfword p, q, r;
  long b, c, pi;
  uchar n;
  scaled delta, h, w;

  if (mem[29999 - memmin].hh.rh == 0 || outputactive)
    goto _L10;
  do {
_L22:
    p = mem[29999 - memmin].hh.rh;
    /*996:*/
    if (lastglue != 65535L)
      deleteglueref(lastglue);
    lastpenalty = 0;
    lastkern = 0;
    if (mem[p - memmin].hh.UU.U2.b0 == 10) {
      lastglue = mem[p - memmin + 1].hh.UU.lh;
      mem[lastglue - memmin].hh.rh++;
    } else {
      lastglue = 65535L;
      if (mem[p - memmin].hh.UU.U2.b0 == 12)
	lastpenalty = mem[p - memmin + 1].int_;
      else if (mem[p - memmin].hh.UU.U2.b0 == 11)
	lastkern = mem[p - memmin + 1].int_;
    }
    /*:996*/
    /*997:*/
    /*1000:*/
    switch (mem[p - memmin].hh.UU.U2.b0) {

    case 0:
    case 1:
    case 2:
      if (pagecontents < 2) {   /*:1001*/
	/*1001:*/
	if (pagecontents == 0)
	  freezepagespecs(2);
	else
	  pagecontents = 2;
	q = newskipparam(9);
	if (mem[tempptr - memmin + 1].int_ > mem[p - memmin + 3].int_)
	  mem[tempptr - memmin + 1].int_ -= mem[p - memmin + 3].int_;
	else
	  mem[tempptr - memmin + 1].int_ = 0;
	mem[q - memmin].hh.rh = p;
	mem[29999 - memmin].hh.rh = q;
	goto _L22;
      } else {
	pagesofar[1] += pagesofar[7] + mem[p - memmin + 3].int_;
	pagesofar[7] = mem[p - memmin + 2].int_;
	goto _L80;
      }
      break;

    /*1002:*/
    /*:1002*/
    case 8:   /*1364:*/
      goto _L80;   /*:1364*/
      break;

    case 10:
      if (pagecontents < 2)
	goto _L31;
      if (mem[pagetail - memmin].hh.UU.U2.b0 >= 9)
	goto _L90;
      pi = 0;
      break;

    case 11:
      if (pagecontents < 2)
	goto _L31;
      if (mem[p - memmin].hh.rh == 0)
	goto _L10;
      if (mem[mem[p - memmin].hh.rh - memmin].hh.UU.U2.b0 != 10)
	goto _L90;
      pi = 0;
      break;

    case 12:
      if (pagecontents < 2)
	goto _L31;
      pi = mem[p - memmin + 1].int_;
      break;

    case 4:
      goto _L80;
      break;

    case 3:   /*1008:*/
      if (pagecontents == 0)
	freezepagespecs(1);
      n = mem[p - memmin].hh.UU.U2.b1;
      r = 30000;
      while (n >= mem[mem[r - memmin].hh.rh - memmin].hh.UU.U2.b1)
	r = mem[r - memmin].hh.rh;
      if (mem[r - memmin].hh.UU.U2.b1 != n) {   /*1009:*/
	q = getnode(4L);
	mem[q - memmin].hh.rh = mem[r - memmin].hh.rh;
	mem[r - memmin].hh.rh = q;
	r = q;
	mem[r - memmin].hh.UU.U2.b1 = n;
	mem[r - memmin].hh.UU.U2.b0 = 0;
	ensurevbox(n);
	if (eqtb[n+3677].hh.rh == 0)
	  mem[r - memmin + 3].int_ = 0;
	else
	  mem[r - memmin + 3].int_ = mem[eqtb[n+3677].hh.rh - memmin + 3].int_ +
	      mem[eqtb[n+3677].hh.rh - memmin + 2].int_;
	mem[r - memmin + 2].hh.UU.lh = 0;
	q = eqtb[n+2899].hh.rh;
	if (eqtb[n+5317].int_ == 1000)
	  h = mem[r - memmin + 3].int_;
	else
	  h = xovern(mem[r - memmin + 3].int_, 1000L) * eqtb[n+5317].int_;
	pagesofar[0] += -h - mem[q - memmin + 1].int_;
	pagesofar[mem[q - memmin].hh.UU.U2.b0 + 2] += mem[q - memmin + 2].int_;
	pagesofar[6] += mem[q - memmin + 3].int_;
	if (mem[q - memmin].hh.UU.U2.b1 != 0 && mem[q - memmin + 3].int_ != 0) {
	  printnl(262);
	  print(998L);
	  printesc(395);
	  printint((long)n);
	  helpptr = 3;
	  helpline[2] = 999;
	  helpline[1] = 1000;
	  helpline[0] = 922;
	  error();
	}
      }  /*:1009*/
      if (mem[r - memmin].hh.UU.U2.b0 == 1)
	insertpenalties += mem[p - memmin + 1].int_;
      else {
	mem[r - memmin + 2].hh.rh = p;
	delta = pagesofar[0] - pagesofar[1] - pagesofar[7] + pagesofar[6];
	if (eqtb[n+5317].int_ == 1000)
	  h = mem[p - memmin + 3].int_;
	else
	  h = xovern(mem[p - memmin + 3].int_, 1000L) * eqtb[n+5317].int_;
	if ((h <= 0 || h <= delta) &&
	    mem[p - memmin + 3].int_ + mem[r - memmin + 3].int_ <=
	    eqtb[n+5850].int_) {
	  pagesofar[0] -= h;
	  mem[r - memmin + 3].int_ += mem[p - memmin + 3].int_;
	} else {
	  if (eqtb[n+5317].int_ <= 0)
	    w = 1073741823L;
	  else {
	    w = pagesofar[0] - pagesofar[1] - pagesofar[7];
	    if (eqtb[n+5317].int_ != 1000)
	      w = xovern(w, eqtb[n+5317].int_) * 1000;
	  }
	  if (w > eqtb[n+5850].int_ - mem[r - memmin + 3].int_)
	    w = eqtb[n+5850].int_ - mem[r - memmin + 3].int_;
	  q = vertbreak(mem[p - memmin + 4].hh.UU.lh, w,
			mem[p - memmin + 2].int_);
	  mem[r - memmin + 3].int_ += bestheightplusdepth;
	  /*if eqtb[5296].int>0 then[1011:]begin begindiagnostic;printnl(1001);
printint(n);print(1002);printscaled(w);printchar(44);
printscaled(bestheightplusdepth);print(931);
if q=0 then printint(-10000)else if mem[q].hh.b0=12 then printint(mem[q
+1].int)else printchar(48);enddiagnostic(false);end[:1011];*/
	  if (eqtb[n+5317].int_ != 1000)
	    bestheightplusdepth = xovern(bestheightplusdepth, 1000L) *
				  eqtb[n+5317].int_;
	  pagesofar[0] -= bestheightplusdepth;
	  mem[r - memmin].hh.UU.U2.b0 = 1;
	  mem[r - memmin + 1].hh.rh = q;
	  mem[r - memmin + 1].hh.UU.lh = p;
	  if (q == 0)
	    insertpenalties -= 10000;
	  else if (mem[q - memmin].hh.UU.U2.b0 == 12)
	    insertpenalties += mem[q - memmin + 1].int_;
	}
      }
      /*1010:*/
      /*:1010*/
      goto _L80;
      break;
      /*:1008*/

    default:
      confusion(993);
      break;
    }/*:1000*/
    /*1005:*/
    if (pi < 10000) {
      /*1007:*/
      if (pagesofar[1] < pagesofar[0]) {
	if (pagesofar[3] != 0 || pagesofar[4] != 0 || pagesofar[5] != 0)
	  b = 0;
	else
	  b = badness(pagesofar[0] - pagesofar[1], pagesofar[2]);
      } else if (pagesofar[1] - pagesofar[0] > pagesofar[6])
	b = 1073741823L;
      else
	b = badness(pagesofar[1] - pagesofar[0], pagesofar[6]);   /*:1007*/
      if (b < 1073741823L) {
	if (pi <= -10000)
	  c = pi;
	else if (b < 10000)
	  c = b + pi + insertpenalties;
	else
	  c = 100000L;
      } else
	c = b;
      if (insertpenalties >= 10000)
	c = 1073741823L;
      /*if eqtb[5296].int>0 then[1006:]begin begindiagnostic;printnl(37);
print(927);printtotals;print(996);printscaled(pagesofar[0]);print(930);
if b=1073741823 then printchar(42)else printint(b);print(931);
printint(pi);print(997);
if c=1073741823 then printchar(42)else printint(c);
if c<=leastpagecost then printchar(35);enddiagnostic(false);end[:1006];*/
      if (c <= leastpagecost) {
	bestpagebreak = p;
	bestsize = pagesofar[0];
	leastpagecost = c;
	r = mem[30000 - memmin].hh.rh;
	while (r != 30000) {
	  mem[r - memmin + 2].hh.UU.lh = mem[r - memmin + 2].hh.rh;
	  r = mem[r - memmin].hh.rh;
	}
      }
      if (c == 1073741823L || pi <= -10000) {
	fireup(p);
	if (outputactive)
	  goto _L10;
	goto _L30;
      }
    }  /*:1005*/
    if (mem[p - memmin].hh.UU.U2.b0 < 10 || mem[p - memmin].hh.UU.U2.b0 > 11)
      goto _L80;
_L90:   /*1004:*/
    if (mem[p - memmin].hh.UU.U2.b0 == 11)
      q = p;
    else {
      q = mem[p - memmin + 1].hh.UU.lh;
      pagesofar[mem[q - memmin].hh.UU.U2.b0 + 2] += mem[q - memmin + 2].int_;
      pagesofar[6] += mem[q - memmin + 3].int_;
      if (mem[q - memmin].hh.UU.U2.b1 != 0 && mem[q - memmin + 3].int_ != 0) {
	printnl(262);
	print(994L);
	helpptr = 4;
	helpline[3] = 995;
	helpline[2] = 963;
	helpline[1] = 964;
	helpline[0] = 922;
	error();
	r = newspec(q);
	mem[r - memmin].hh.UU.U2.b1 = 0;
	deleteglueref(q);
	mem[p - memmin + 1].hh.UU.lh = r;
	q = r;
      }
    }
    pagesofar[1] += pagesofar[7] + mem[q - memmin + 1].int_;
    pagesofar[7] = 0;   /*:1004*/
_L80:   /*1003:*/
    if (pagesofar[7] > pagemaxdepth) {
      pagesofar[1] += pagesofar[7] - pagemaxdepth;
      pagesofar[7] = pagemaxdepth;
    }
    /*:1003*/
    /*998:*/
    mem[pagetail - memmin].hh.rh = p;
    pagetail = p;
    mem[29999 - memmin].hh.rh = mem[p - memmin].hh.rh;
    mem[p - memmin].hh.rh = 0;
    goto _L30;   /*:998*/
_L31:   /*999:*/
    mem[29999 - memmin].hh.rh = mem[p - memmin].hh.rh;
    mem[p - memmin].hh.rh = 0;   /*:999*/
    flushnodelist(p);
_L30: ;   /*:997*/
  } while (mem[29999 - memmin].hh.rh != 0);
  /*995:*/
  if (nestptr == 0)
    curlist.tailfield = 29999;
  else
    nest[0].tailfield = 29999;   /*:995*/
_L10: ;
}


/*:994*/
/*1030:*/
/*1043:*/
Static Void appspace()
{
  halfword q;

  if (curlist.auxfield.hh.UU.lh >= 2000 && eqtb[2894].hh.rh != 0)
    q = newparamglue(13);
  else {
    if (eqtb[2893].hh.rh != 0)
      mainp = eqtb[2893].hh.rh;
    else {
      mainp = fontglue[eqtb[3933].hh.rh];
      if (mainp == 0) {
	mainp = newspec(0);
	maink = parambase[eqtb[3933].hh.rh] + 2;
	mem[mainp - memmin + 1].int_ = fontinfo[maink].int_;
	mem[mainp - memmin + 2].int_ = fontinfo[maink+1].int_;
	mem[mainp - memmin + 3].int_ = fontinfo[maink+2].int_;
	fontglue[eqtb[3933].hh.rh] = mainp;
      }
    }
    /*1042:*/
    /*:1042*/
    mainp = newspec(mainp);
    /*1044:*/
    if (curlist.auxfield.hh.UU.lh >= 2000)
      mem[mainp - memmin + 1].int_ += fontinfo[parambase[eqtb[3933].hh.rh] + 7].int_;
    mem[mainp - memmin + 2].int_ = xnoverd(mem[mainp - memmin + 2].int_,
	(long)curlist.auxfield.hh.UU.lh, 1000L);
    mem[mainp - memmin + 3].int_ = xnoverd(mem[mainp - memmin + 3].int_,
	1000L, (long)curlist.auxfield.hh.UU.lh);
    /*:1044*/
    q = newglue(mainp);
    mem[mainp - memmin].hh.rh = 0;
  }
  mem[curlist.tailfield - memmin].hh.rh = q;
  curlist.tailfield = q;
}


/*:1043*/
/*1047:*/
Static Void insertdollarsign()
{
  backinput();
  curtok = 804;
  printnl(262);
  print(1017L);
  helpptr = 2;
  helpline[1] = 1018;
  helpline[0] = 1019;
  inserror();
}


/*:1047*/
/*1049:*/
Static Void youcant()
{
  printnl(262);
  print(685L);
  printcmdchr(curcmd, curchr);
  print(1020L);
  printmode((long)curlist.modefield);
}


/*:1049*/
/*1050:*/
Static Void reportillegalcase()
{
  youcant();
  helpptr = 4;
  helpline[3] = 1021;
  helpline[2] = 1022;
  helpline[1] = 1023;
  helpline[0] = 1024;
  error();
}


/*:1050*/
/*1051:*/
Static boolean privileged()
{
  if (curlist.modefield > 0)
    return true;
  else {
    reportillegalcase();
    return false;
  }
}


/*:1051*/
/*1054:*/
Static boolean itsallover()
{
  boolean Result;

  if (privileged()) {
    if (29998 == pagetail && curlist.headfield == curlist.tailfield &&
	deadcycles == 0) {
      Result = true;
      goto _L10;
    }
    backinput();
    mem[curlist.tailfield - memmin].hh.rh = newnullbox();
    curlist.tailfield = mem[curlist.tailfield - memmin].hh.rh;
    mem[curlist.tailfield - memmin + 1].int_ = eqtb[5832].int_;
    mem[curlist.tailfield - memmin].hh.rh = newglue(8);
    curlist.tailfield = mem[curlist.tailfield - memmin].hh.rh;
    mem[curlist.tailfield - memmin].hh.rh = newpenalty(-1073741824L);
    curlist.tailfield = mem[curlist.tailfield - memmin].hh.rh;
    buildpage();
  }
  Result = false;
_L10:
  return Result;
}


/*:1054*/
/*1060:*/
Static Void appendglue()
{
  smallnumber s;

  s = curchr;
  switch (s) {

  case 0:
    curval = 4;
    break;

  case 1:
    curval = 8;
    break;

  case 2:
    curval = 12;
    break;

  case 3:
    curval = 16;
    break;

  case 4:
    scanglue(2);
    break;

  case 5:
    scanglue(3);
    break;
  }
  mem[curlist.tailfield - memmin].hh.rh = newglue((int)curval);
  curlist.tailfield = mem[curlist.tailfield - memmin].hh.rh;
  if (s < 4)
    return;
  mem[curval - memmin].hh.rh--;
  if (s > 4)
    mem[curlist.tailfield - memmin].hh.UU.U2.b1 = 99;
}


/*:1060*/
/*1061:*/
Static Void appendkern()
{
  quarterword s;

  s = curchr;
  scandimen(s == 99, false, false);
  mem[curlist.tailfield - memmin].hh.rh = newkern(curval);
  curlist.tailfield = mem[curlist.tailfield - memmin].hh.rh;
  mem[curlist.tailfield - memmin].hh.UU.U2.b1 = s;
}


/*:1061*/
/*1064:*/
Static Void offsave()
{
  halfword p;

  if (curgroup == 0) {   /*1066:*/
    printnl(262);
    print(777L);
    printcmdchr(curcmd, curchr);
    helpptr = 1;
    helpline[0] = 1043;
    error();
    return;
  }
  /*:1066*/
  backinput();
  p = getavail();
  mem[29997 - memmin].hh.rh = p;
  printnl(262);
  print(625L);   /*1065:*/
  switch (curgroup) {   /*:1065*/

  case 14:
    mem[p - memmin].hh.UU.lh = 6711;
    printesc(516);
    break;

  case 15:
    mem[p - memmin].hh.UU.lh = 804;
    printchar(36);
    break;

  case 16:
    mem[p - memmin].hh.UU.lh = 6712;
    mem[p - memmin].hh.rh = getavail();
    p = mem[p - memmin].hh.rh;
    mem[p - memmin].hh.UU.lh = 3118;
    printesc(1042);
    break;

  default:
    mem[p - memmin].hh.UU.lh = 637;
    printchar(125);
    break;
  }
  print(626L);
  begintokenlist(mem[29997 - memmin].hh.rh, 4);
  helpptr = 5;
  helpline[4] = 1037;
  helpline[3] = 1038;
  helpline[2] = 1039;
  helpline[1] = 1040;
  helpline[0] = 1041;
  error();
}


/*:1064*/
/*1069:*/
Static Void extrarightbrace()
{
  printnl(262);
  print(1048L);
  switch (curgroup) {

  case 14:
    printesc(516);
    break;

  case 15:
    printchar(36);
    break;

  case 16:
    printesc(877);
    break;
  }
  helpptr = 5;
  helpline[4] = 1049;
  helpline[3] = 1050;
  helpline[2] = 1051;
  helpline[1] = 1052;
  helpline[0] = 1053;
  error();
  alignstate++;
}


/*:1069*/
/*1070:*/
Static Void normalparagraph()
{
  if (eqtb[5281].int_ != 0)
    eqworddefine(5282, 0L);
  if (eqtb[5846].int_ != 0)
    eqworddefine(5847, 0L);
  if (eqtb[5303].int_ != 1)
    eqworddefine(5304, 1L);
  if (eqtb[3411].hh.rh != 0)
    eqdefine(3412, 118, 0);
}


/*:1070*/
/*1075:*/
Static Void boxend(boxcontext)
long boxcontext;
{
  halfword p;

  if (boxcontext < 1073741824L) {   /*1076:*/
    if (curbox == 0)
      return;
    mem[curbox - memmin + 4].int_ = boxcontext;
    if (abs(curlist.modefield) == 1) {
      appendtovlist(curbox);
      if (adjusttail != 0) {
	if (29995 != adjusttail) {
	  mem[curlist.tailfield - memmin].hh.rh = mem[29995 - memmin].hh.rh;
	  curlist.tailfield = adjusttail;
	}
	adjusttail = 0;
      }
      if (curlist.modefield > 0)
	buildpage();
      return;
    }
    if (abs(curlist.modefield) == 102)
      curlist.auxfield.hh.UU.lh = 1000;
    else {
      p = newnoad();
      mem[p - memmin + 1].hh.rh = 2;
      mem[p - memmin + 1].hh.UU.lh = curbox;
      curbox = p;
    }
    mem[curlist.tailfield - memmin].hh.rh = curbox;
    curlist.tailfield = curbox;
    return;
  }
  /*:1076*/
  if (boxcontext < 1073742336L) {   /*1077:*/
    if (boxcontext < 1073742080L)
      eqdefine((int)(boxcontext - 1073738146L), 119, curbox);
    else
      geqdefine((int)(boxcontext - 1073738402L), 119, curbox);
    return;
  }
  /*:1077*/
  if (curbox == 0)
    return;
  if (boxcontext <= 1073742336L) {   /*1078:*/
    shipout(curbox);
    return;
  }
  /*404:*/
  /*:1078*/
  do {
    getxtoken();   /*:404*/
  } while (curcmd == 10 || curcmd == 0);
  if (curcmd == 26 && abs(curlist.modefield) != 1 ||
      curcmd == 27 && abs(curlist.modefield) == 1) {
    appendglue();
    mem[curlist.tailfield - memmin].hh.UU.U2.b1 = boxcontext - 1073742237L;
    mem[curlist.tailfield - memmin + 1].hh.rh = curbox;
    return;
  }
  printnl(262);
  print(1066L);
  helpptr = 3;
  helpline[2] = 1067;
  helpline[1] = 1068;
  helpline[0] = 1069;
  backerror();
  flushnodelist(curbox);
}


/*:1075*/
/*1079:*/
Static Void beginbox(boxcontext)
long boxcontext;
{
  halfword p, q;
  quarterword m;
  halfword k;
  eightbits n;
  quarterword FORLIM;

  switch (curchr) {

  case 0:
    scaneightbitint();
    curbox = eqtb[curval+3677].hh.rh;
    eqtb[curval+3677].hh.rh = 0;
    break;

  case 1:
    scaneightbitint();
    curbox = copynodelist(eqtb[curval+3677].hh.rh);
    break;

  case 2:   /*1080:*/
    curbox = 0;
    if (abs(curlist.modefield) == 203) {
      youcant();
      helpptr = 1;
      helpline[0] = 1070;
      error();
    } else if (curlist.modefield == 1 &&
	       curlist.headfield == curlist.tailfield) {
      youcant();
      helpptr = 2;
      helpline[1] = 1071;
      helpline[0] = 1072;
      error();
    } else {
      if (curlist.tailfield < himemmin) {
	if (mem[curlist.tailfield - memmin].hh.UU.U2.b0 == 0 ||
	    mem[curlist.tailfield - memmin].hh.UU.U2.b0 == 1)
	{   /*1081:*/
	  q = curlist.headfield;
	  do {
	    p = q;
	    if (q < himemmin) {
	      if (mem[q - memmin].hh.UU.U2.b0 == 7) {
		FORLIM = mem[q - memmin].hh.UU.U2.b1;
		for (m = 1; m <= FORLIM; m++)
		  p = mem[p - memmin].hh.rh;
		if (p == curlist.tailfield)
		  goto _L30;
	      }
	    }
	    q = mem[p - memmin].hh.rh;
	  } while (q != curlist.tailfield);
	  curbox = curlist.tailfield;
	  mem[curbox - memmin + 4].int_ = 0;
	  curlist.tailfield = p;
	  mem[p - memmin].hh.rh = 0;
_L30: ;
	}  /*:1081*/
      }
    }
    break;
    /*:1080*/

  case 3:   /*1082:*/
    scaneightbitint();
    n = curval;
    if (!scankeyword(842)) {
      printnl(262);
      print(1073L);
      helpptr = 2;
      helpline[1] = 1074;
      helpline[0] = 1075;
      error();
    }
    scandimen(false, false, false);
    curbox = vsplit(n, curval);
    break;
    /*:1082*/
    /*1083:*/

  default:
    k = curchr - 4;
    savestack[saveptr].int_ = boxcontext;
    if (k == 102) {
      if (boxcontext < 1073741824L && abs(curlist.modefield) == 1)
	scanspec(3, true);
      else
	scanspec(2, true);
    } else {
      if (k == 1)
	scanspec(4, true);
      else {
	scanspec(5, true);
	k = 1;
      }
      normalparagraph();
    }
    pushnest();
    curlist.modefield = -k;
    if (k == 1) {
      curlist.auxfield.int_ = -65536000L;
      if (eqtb[3417].hh.rh != 0)
	begintokenlist(eqtb[3417].hh.rh, 11);
    } else {
      curlist.auxfield.hh.UU.lh = 1000;
      if (eqtb[3416].hh.rh != 0)
	begintokenlist(eqtb[3416].hh.rh, 10);
    }
    goto _L10;   /*:1083*/
    break;
  }
  boxend(boxcontext);
_L10: ;
}


/*:1079*/
/*1084:*/
Static Void scanbox(boxcontext)
long boxcontext;
{   /*404:*/
  do {
    getxtoken();   /*:404*/
  } while (curcmd == 10 || curcmd == 0);
  if (curcmd == 20) {
    beginbox(boxcontext);
    return;
  }
  if (boxcontext >= 1073742337L && (curcmd == 36 || curcmd == 35)) {
    curbox = scanrulespec();
    boxend(boxcontext);
    return;
  }
  printnl(262);
  print(1076L);
  helpptr = 3;
  helpline[2] = 1077;
  helpline[1] = 1078;
  helpline[0] = 1079;
  backerror();
}


/*:1084*/
/*1086:*/
Static Void package(c)
smallnumber c;
{
  scaled h, d;
  halfword p;

  d = eqtb[5836].int_;
  unsave();
  saveptr -= 3;
  if (curlist.modefield == -102)
    curbox = hpack(mem[curlist.headfield - memmin].hh.rh,
		   savestack[saveptr+2].int_, (int)savestack[saveptr+1].int_);
  else {   /*1087:*/
    curbox = vpackage(mem[curlist.headfield - memmin].hh.rh,
		      savestack[saveptr+2].int_,
		      (int)savestack[saveptr+1].int_, d);
    if (c == 4) {   /*:1087*/
      h = 0;
      p = mem[curbox - memmin + 5].hh.rh;
      if (p != 0) {
	if (mem[p - memmin].hh.UU.U2.b0 <= 2)
	  h = mem[p - memmin + 3].int_;
      }
      mem[curbox - memmin + 2].int_ += mem[curbox - memmin + 3].int_ - h;
      mem[curbox - memmin + 3].int_ = h;
    }
  }
  popnest();
  boxend(savestack[saveptr].int_);
}


/*:1086*/
/*1091:*/
Static smallnumber normmin(h)
long h;
{
  if (h <= 0)
    return 1;
  else if (h >= 63)
    return 63;
  else
    return h;
}


Static Void newgraf(indented)
boolean indented;
{
  curlist.pgfield = 0;
  if (curlist.modefield == 1 || curlist.headfield != curlist.tailfield) {
    mem[curlist.tailfield - memmin].hh.rh = newparamglue(2);
    curlist.tailfield = mem[curlist.tailfield - memmin].hh.rh;
  }
  pushnest();
  curlist.modefield = 102;
  curlist.auxfield.hh.UU.lh = 1000;
  if (eqtb[5312].int_ <= 0)
    curlang = 0;
  else if (eqtb[5312].int_ > 255)
    curlang = 0;
  else
    curlang = eqtb[5312].int_;
  curlist.auxfield.hh.rh = curlang;
  curlist.pgfield =
    (normmin(eqtb[5313].int_) * 64 + normmin(eqtb[5314].int_)) * 65536L + curlang;
  if (indented) {
    curlist.tailfield = newnullbox();
    mem[curlist.headfield - memmin].hh.rh = curlist.tailfield;
    mem[curlist.tailfield - memmin + 1].int_ = eqtb[5829].int_;
  }
  if (eqtb[3413].hh.rh != 0)
    begintokenlist(eqtb[3413].hh.rh, 7);
  if (nestptr == 1)
    buildpage();
}


/*:1091*/
/*1093:*/
Static Void indentinhmode()
{
  halfword p, q;

  if (curchr <= 0)
    return;
  p = newnullbox();
  mem[p - memmin + 1].int_ = eqtb[5829].int_;
  if (abs(curlist.modefield) == 102)
    curlist.auxfield.hh.UU.lh = 1000;
  else {
    q = newnoad();
    mem[q - memmin + 1].hh.rh = 2;
    mem[q - memmin + 1].hh.UU.lh = p;
    p = q;
  }
  mem[curlist.tailfield - memmin].hh.rh = p;
  curlist.tailfield = mem[curlist.tailfield - memmin].hh.rh;
}


/*:1093*/
/*1095:*/
Static Void headforvmode()
{
  if (curlist.modefield < 0) {
    if (curcmd != 36) {
      offsave();
      return;
    }
    printnl(262);
    print(685L);
    printesc(521);
    print(1082L);
    helpptr = 2;
    helpline[1] = 1083;
    helpline[0] = 1084;
    error();
    return;
  }
  backinput();
  curtok = partoken;
  backinput();
  curinput.indexfield = 4;
}


/*:1095*/
/*1096:*/
Static Void endgraf()
{
  if (curlist.modefield != 102)
    return;
  if (curlist.headfield == curlist.tailfield)
    popnest();
  else
    linebreak(eqtb[5268].int_);
  normalparagraph();
  errorcount = 0;
}


/*:1096*/
/*1099:*/
Static Void begininsertoradjust()
{
  if (curcmd == 38)
    curval = 255;
  else {
    scaneightbitint();
    if (curval == 255) {
      printnl(262);
      print(1085L);
      printesc(330);
      printint(255L);
      helpptr = 1;
      helpline[0] = 1086;
      error();
      curval = 0;
    }
  }
  savestack[saveptr].int_ = curval;
  saveptr++;
  newsavelevel(11);
  scanleftbrace();
  normalparagraph();
  pushnest();
  curlist.modefield = -1;
  curlist.auxfield.int_ = -65536000L;
}


/*:1099*/
/*1101:*/
Static Void makemark()
{
  halfword p;

  p = scantoks(false, true);
  p = getnode(2L);
  mem[p - memmin].hh.UU.U2.b0 = 4;
  mem[p - memmin].hh.UU.U2.b1 = 0;
  mem[p - memmin + 1].int_ = defref;
  mem[curlist.tailfield - memmin].hh.rh = p;
  curlist.tailfield = p;
}


/*:1101*/
/*1103:*/
Static Void appendpenalty()
{
  scanint();
  mem[curlist.tailfield - memmin].hh.rh = newpenalty(curval);
  curlist.tailfield = mem[curlist.tailfield - memmin].hh.rh;
  if (curlist.modefield == 1)
    buildpage();
}


/*:1103*/
/*1105:*/
Static Void deletelast()
{
  halfword p, q;
  quarterword m, FORLIM;

  if (curlist.modefield == 1 && curlist.tailfield == curlist.headfield)
  {   /*1106:*/
    if (curchr != 10 || lastglue != 65535L) {
      youcant();
      helpptr = 2;
      helpline[1] = 1071;
      helpline[0] = 1087;
      if (curchr == 11)
	helpline[0] = 1088;
      else if (curchr != 10)
	helpline[0] = 1089;
      error();
    }
  }
  /*:1106*/
  else {
    if (curlist.tailfield < himemmin) {
      if (mem[curlist.tailfield - memmin].hh.UU.U2.b0 == curchr) {
	q = curlist.headfield;
	do {
	  p = q;
	  if (q < himemmin) {
	    if (mem[q - memmin].hh.UU.U2.b0 == 7) {
	      FORLIM = mem[q - memmin].hh.UU.U2.b1;
	      for (m = 1; m <= FORLIM; m++)
		p = mem[p - memmin].hh.rh;
	      if (p == curlist.tailfield)
		goto _L10;
	    }
	  }
	  q = mem[p - memmin].hh.rh;
	} while (q != curlist.tailfield);
	mem[p - memmin].hh.rh = 0;
	flushnodelist(curlist.tailfield);
	curlist.tailfield = p;
      }
    }
  }
_L10: ;
}


/*:1105*/
/*1110:*/
Static Void unpackage()
{
  halfword p;
  char c;

  c = curchr;
  scaneightbitint();
  p = eqtb[curval+3677].hh.rh;
  if (p == 0)
    goto _L10;
  if (abs(curlist.modefield) == 203 ||
      abs(curlist.modefield) == 1 && mem[p - memmin].hh.UU.U2.b0 != 1 ||
      abs(curlist.modefield) == 102 && mem[p - memmin].hh.UU.U2.b0 != 0) {
    printnl(262);
    print(1097L);
    helpptr = 3;
    helpline[2] = 1098;
    helpline[1] = 1099;
    helpline[0] = 1100;
    error();
    goto _L10;
  }
  if (c == 1)
    mem[curlist.tailfield - memmin].hh.rh = copynodelist(mem[p - memmin + 5].hh.rh);
  else {
    mem[curlist.tailfield - memmin].hh.rh = mem[p - memmin + 5].hh.rh;
    eqtb[curval+3677].hh.rh = 0;
    freenode(p, 7);
  }
  while (mem[curlist.tailfield - memmin].hh.rh != 0)
    curlist.tailfield = mem[curlist.tailfield - memmin].hh.rh;
_L10: ;
}


/*:1110*/
/*1113:*/
Static Void appenditaliccorrection()
{
  halfword p;
  internalfontnumber f;

  if (curlist.tailfield != curlist.headfield) {
    if (curlist.tailfield >= himemmin)
      p = curlist.tailfield;
    else if (mem[curlist.tailfield - memmin].hh.UU.U2.b0 == 6)
      p = curlist.tailfield + 1;
    else
      goto _L10;
    f = mem[p - memmin].hh.UU.U2.b0;
    mem[curlist.tailfield - memmin].hh.rh =
      newkern(
	      fontinfo[italicbase[f] +
		       fontinfo[charbase[f] + mem[p - memmin].hh.UU.U2.b1].
		       qqqq.b2 / 4].int_);
/* p2c: tex.p, line 4676: 
 * Note: Line breaker spent 0.0 seconds, 5000 tries on line 18362 [251] */
    curlist.tailfield = mem[curlist.tailfield - memmin].hh.rh;
    mem[curlist.tailfield - memmin].hh.UU.U2.b1 = 1;
  }
_L10: ;
}


/*:1113*/
/*1117:*/
Static Void appenddiscretionary()
{
  long c;

  mem[curlist.tailfield - memmin].hh.rh = newdisc();
  curlist.tailfield = mem[curlist.tailfield - memmin].hh.rh;
  if (curchr == 1) {
    c = hyphenchar[eqtb[3933].hh.rh];
    if (c >= 0) {
      if (c < 256)
	mem[curlist.tailfield - memmin + 1].hh.UU.lh = newcharacter(
	    eqtb[3933].hh.rh, (int)c);
    }
    return;
  }
  saveptr++;
  savestack[saveptr-1].int_ = 0;
  newsavelevel(10);
  scanleftbrace();
  pushnest();
  curlist.modefield = -102;
  curlist.auxfield.hh.UU.lh = 1000;
}


/*:1117*/
/*1119:*/
Static Void builddiscretionary()
{
  halfword p, q;
  long n = 0;

  unsave();   /*1121:*/
  q = curlist.headfield;
  p = mem[q - memmin].hh.rh;
  while (p != 0) {
    if (p < himemmin) {
      if (mem[p - memmin].hh.UU.U2.b0 > 2) {
	if (mem[p - memmin].hh.UU.U2.b0 != 11) {
	  if (mem[p - memmin].hh.UU.U2.b0 != 6) {
	    printnl(262);
	    print(1107L);
	    helpptr = 1;
	    helpline[0] = 1108;
	    error();
	    begindiagnostic();
	    printnl(1109);
	    showbox(p);
	    enddiagnostic(true);
	    flushnodelist(p);
	    mem[q - memmin].hh.rh = 0;
	    goto _L30;
	  }
	}
      }
    }
    q = p;
    p = mem[q - memmin].hh.rh;
    n++;
  }
_L30:   /*:1121*/
  p = mem[curlist.headfield - memmin].hh.rh;
  popnest();
  switch (savestack[saveptr-1].int_) {

  case 0:
    mem[curlist.tailfield - memmin + 1].hh.UU.lh = p;
    break;

  case 1:
    mem[curlist.tailfield - memmin + 1].hh.rh = p;
    break;

  case 2:   /*1120:*/
    if (n > 0 && abs(curlist.modefield) == 203) {
      printnl(262);
      print(1101L);
      printesc(349);
      helpptr = 2;
      helpline[1] = 1102;
      helpline[0] = 1103;
      flushnodelist(p);
      n = 0;
      error();
    } else
      mem[curlist.tailfield - memmin].hh.rh = p;
    if (n <= 255)
      mem[curlist.tailfield - memmin].hh.UU.U2.b1 = n;
    else {
      printnl(262);
      print(1104L);
      helpptr = 2;
      helpline[1] = 1105;
      helpline[0] = 1106;
      error();
    }
    if (n > 0)
      curlist.tailfield = q;
    saveptr--;
    goto _L10;
    break;
    /*:1120*/
  }
  savestack[saveptr-1].int_++;
  newsavelevel(10);
  scanleftbrace();
  pushnest();
  curlist.modefield = -102;
  curlist.auxfield.hh.UU.lh = 1000;
_L10: ;
}


/*:1119*/
/*1123:*/
Static Void makeaccent()
{
  double s, t;
  halfword p;
  halfword q = 0;
  halfword r;
  internalfontnumber f;
  scaled a, h, x, w, delta;
  fourquarters i;

  scancharnum();
  f = eqtb[3933].hh.rh;
  p = newcharacter(f, (int)curval);
  if (p == 0)
    return;
  x = fontinfo[parambase[f] + 5].int_;
  s = fontinfo[parambase[f] + 1].int_ / 65536.0;
  a = fontinfo[widthbase[f] +
	       fontinfo[charbase[f] + mem[p - memmin].hh.UU.U2.b1].qqqq.b0].int_;
  doassignments();   /*1124:*/
  f = eqtb[3933].hh.rh;
  if (curcmd == 11 || curcmd == 12 || curcmd == 68)
    q = newcharacter(f, curchr);
  else if (curcmd == 16) {
    scancharnum();
    q = newcharacter(f, (int)curval);
  } else {
    backinput();
    /*:1124*/
  }
  if (q != 0) {   /*1125:*/
    t = fontinfo[parambase[f] + 1].int_ / 65536.0;
    i = fontinfo[charbase[f] + mem[q - memmin].hh.UU.U2.b1].qqqq;
    w = fontinfo[widthbase[f] + i.b0].int_;
    h = fontinfo[heightbase[f] + i.b1 / 16].int_;
    if (h != x) {
      p = hpack(p, 0L, 1);
      mem[p - memmin + 4].int_ = x - h;
    }
    delta = (long)floor((w - a) / 2.0 + h * t - x * s + 0.5);
    r = newkern(delta);
    mem[r - memmin].hh.UU.U2.b1 = 2;
    mem[curlist.tailfield - memmin].hh.rh = r;
    mem[r - memmin].hh.rh = p;
    curlist.tailfield = newkern(-a - delta);
    mem[curlist.tailfield - memmin].hh.UU.U2.b1 = 2;
    mem[p - memmin].hh.rh = curlist.tailfield;
    p = q;
  }  /*:1125*/
  mem[curlist.tailfield - memmin].hh.rh = p;
  curlist.tailfield = p;
  curlist.auxfield.hh.UU.lh = 1000;
}


/*:1123*/
/*1127:*/
Static Void alignerror()
{
  if (labs(alignstate) > 2) {   /*1128:*/
    printnl(262);
    print(1114L);
    printcmdchr(curcmd, curchr);
    if (curtok == 1062) {
      helpptr = 6;
      helpline[5] = 1115;
      helpline[4] = 1116;
      helpline[3] = 1117;
      helpline[2] = 1118;
      helpline[1] = 1119;
      helpline[0] = 1120;
    } else {
      helpptr = 5;
      helpline[4] = 1115;
      helpline[3] = 1121;
      helpline[2] = 1118;
      helpline[1] = 1119;
      helpline[0] = 1120;
    }
    error();
    return;
  }
  /*:1128*/
  backinput();
  if (alignstate < 0) {
    printnl(262);
    print(657L);
    alignstate++;
    curtok = 379;
  } else {
    printnl(262);
    print(1110L);
    alignstate--;
    curtok = 637;
  }
  helpptr = 3;
  helpline[2] = 1111;
  helpline[1] = 1112;
  helpline[0] = 1113;
  inserror();
}


/*:1127*/
/*1129:*/
Static Void noalignerror()
{
  printnl(262);
  print(1114L);
  printesc(527);
  helpptr = 2;
  helpline[1] = 1122;
  helpline[0] = 1123;
  error();
}


Static Void omiterror()
{
  printnl(262);
  print(1114L);
  printesc(530);
  helpptr = 2;
  helpline[1] = 1124;
  helpline[0] = 1123;
  error();
}


/*:1129*/
/*1131:*/
Static Void doendv()
{
  baseptr = inputptr;
  inputstack[baseptr] = curinput;
  while (inputstack[baseptr].indexfield != 2 &&
	 inputstack[baseptr].locfield == 0 &&
	 inputstack[baseptr].statefield == 0)
    baseptr--;
  if (inputstack[baseptr].indexfield != 2 ||
      inputstack[baseptr].locfield != 0 ||
      inputstack[baseptr].statefield != 0)
    fatalerror(595);
  if (curgroup != 6) {
    offsave();
    return;
  }
  endgraf();
  if (fincol())
    finrow();
}


/*:1131*/
/*1135:*/
Static Void cserror()
{
  printnl(262);
  print(777L);
  printesc(505);
  helpptr = 1;
  helpline[0] = 1126;
  error();
}


/*:1135*/
/*1136:*/
Static Void pushmath(c)
groupcode c;
{
  pushnest();
  curlist.modefield = -203;
  curlist.auxfield.int_ = 0;
  newsavelevel(c);
}


/*:1136*/
/*1138:*/
Static Void initmath()
{
  scaled w, l, s, v, d;
  halfword p, q;
  internalfontnumber f;
  long n;

  gettoken();
  if (curcmd == 3 && curlist.modefield > 0) {   /*1145:*/
    if (curlist.headfield == curlist.tailfield) {
      popnest();
      w = -1073741823L;
    } else {
      linebreak(eqtb[5269].int_);
      /*1146:*/
      v = mem[justbox - memmin + 4].int_ +
	  fontinfo[parambase[eqtb[3933].hh.rh] + 6].int_ * 2;
      w = -1073741823L;
      p = mem[justbox - memmin + 5].hh.rh;
      while (p != 0) {   /*1147:*/
_L21:
	if (p >= himemmin) {
	  f = mem[p - memmin].hh.UU.U2.b0;
	  d = fontinfo[widthbase[f] +
		  fontinfo[charbase[f] + mem[p - memmin].hh.UU.U2.b1].qqqq.b0].int_;
	  goto _L40;
	}
	switch (mem[p - memmin].hh.UU.U2.b0) {   /*:1147*/

	case 0:
	case 1:
	case 2:
	  d = mem[p - memmin + 1].int_;
	  goto _L40;
	  break;

	case 6:   /*652:*/
	  mem[29988 - memmin] = mem[p - memmin + 1];
	  mem[29988 - memmin].hh.rh = mem[p - memmin].hh.rh;
	  p = 29988;
	  goto _L21;
	  break;
	  /*:652*/

	case 11:
	case 9:
	  d = mem[p - memmin + 1].int_;
	  break;

	case 10:   /*1148:*/
	  q = mem[p - memmin + 1].hh.UU.lh;
	  d = mem[q - memmin + 1].int_;
	  if (mem[justbox - memmin + 5].hh.UU.U2.b0 == 1) {
	    if (mem[justbox - memmin + 5].hh.UU.U2.b1 ==
		mem[q - memmin].hh.UU.U2.b0 && mem[q - memmin + 2].int_ != 0)
	      v = 1073741823L;
	  } else if (mem[justbox - memmin + 5].hh.UU.U2.b0 == 2) {
	    if (mem[justbox - memmin + 5].hh.UU.U2.b1 ==
		mem[q - memmin].hh.UU.U2.b1 && mem[q - memmin + 3].int_ != 0)
	      v = 1073741823L;
	  }
	  if (mem[p - memmin].hh.UU.U2.b1 >= 100)
	    goto _L40;
	  break;
	  /*:1148*/

	case 8:   /*1361:*/
	  d = 0;   /*:1361*/
	  break;

	default:
	  d = 0;
	  break;
	}
	if (v < 1073741823L)
	  v += d;
	goto _L45;
_L40:
	if (v >= 1073741823L) {
	  w = 1073741823L;
	  goto _L30;
	}
	v += d;
	w = v;
_L45:
	p = mem[p - memmin].hh.rh;
      }
_L30: ;   /*:1146*/
    }
    /*1149:*/
    if (eqtb[3411].hh.rh == 0) {
      if (eqtb[5846].int_ != 0 &&
	  (eqtb[5303].int_ >= 0 && curlist.pgfield + 2 > eqtb[5303].int_ ||
	   curlist.pgfield + 1 < -eqtb[5303].int_)) {
	l = eqtb[5832].int_ - labs(eqtb[5846].int_);
	if (eqtb[5846].int_ > 0)
	  s = eqtb[5846].int_;
	else
	  s = 0;
      } else {
	l = eqtb[5832].int_;
	s = 0;
      }
    } else {
      n = mem[eqtb[3411].hh.rh - memmin].hh.UU.lh;
      if (curlist.pgfield + 2 >= n)
	p = eqtb[3411].hh.rh + n * 2;
      else
	p = eqtb[3411].hh.rh + (curlist.pgfield + 2) * 2;
      s = mem[p - memmin - 1].int_;
      l = mem[p - memmin].int_;
    }
    /*:1149*/
    pushmath(15);
    curlist.modefield = 203;
    eqworddefine(5307, -1L);
    eqworddefine(5843, w);
    eqworddefine(5844, l);
    eqworddefine(5845, s);
    if (eqtb[3415].hh.rh != 0)
      begintokenlist(eqtb[3415].hh.rh, 9);
    if (nestptr == 1)
      buildpage();
    return;
  }
  /*:1145*/
  backinput();
  /*1139:*/
  pushmath(15);
  eqworddefine(5307, -1L);
  if (eqtb[3414].hh.rh != 0)   /*:1139*/
    begintokenlist(eqtb[3414].hh.rh, 8);
}


/*:1138*/
/*1142:*/
Static Void starteqno()
{
  savestack[saveptr].int_ = curchr;
  saveptr++;
  /*1139:*/
  pushmath(15);
  eqworddefine(5307, -1L);
  if (eqtb[3414].hh.rh != 0)   /*:1139*/
    begintokenlist(eqtb[3414].hh.rh, 8);
}


/*:1142*/
/*1151:*/
Static Void scanmath(p)
halfword p;
{
  long c;

_L20:   /*404:*/
  do {
    getxtoken();   /*:404*/
  } while (curcmd == 10 || curcmd == 0);
_L21:
  switch (curcmd) {

  case 11:
  case 12:
  case 68:
    c = eqtb[curchr+5006].hh.rh;
    if (c == 32768L) {   /*1152:*/
      curcs = curchr + 1;
      curcmd = eqtb[curcs-1].hh.UU.U2.b0;
      curchr = eqtb[curcs-1].hh.rh;
      xtoken();
      backinput();   /*:1152*/
      goto _L20;
    }
    break;

  case 16:
    scancharnum();
    curchr = curval;
    curcmd = 68;
    goto _L21;
    break;

  case 17:
    scanfifteenbitint();
    c = curval;
    break;

  case 69:
    c = curchr;
    break;

  case 15:   /*1153:*/
    scantwentysevenbitint();
    c = curval / 4096;
    break;

  default:
    backinput();
    scanleftbrace();
    savestack[saveptr].int_ = p;
    saveptr++;
    pushmath(9);
    goto _L10;   /*:1153*/
    break;
  }
  mem[p - memmin].hh.rh = 1;
  mem[p - memmin].hh.UU.U2.b1 = c & 255;
  if (c >= 28672 && (unsigned long)eqtb[5306].int_ < 16)
    mem[p - memmin].hh.UU.U2.b0 = eqtb[5306].int_;
  else
    mem[p - memmin].hh.UU.U2.b0 = (c / 256) & 15;
_L10: ;
}


/*:1151*/
/*1155:*/
Static Void setmathchar(c)
long c;
{
  halfword p;

  if (c >= 32768L) {   /*1152:*/
    curcs = curchr + 1;
    curcmd = eqtb[curcs-1].hh.UU.U2.b0;
    curchr = eqtb[curcs-1].hh.rh;
    xtoken();
    backinput();
    return;
  }
  /*:1152*/
  p = newnoad();
  mem[p - memmin + 1].hh.rh = 1;
  mem[p - memmin + 1].hh.UU.U2.b1 = c & 255;
  mem[p - memmin + 1].hh.UU.U2.b0 = (c / 256) & 15;
  if (c >= 28672) {
    if ((unsigned long)eqtb[5306].int_ < 16)
      mem[p - memmin + 1].hh.UU.U2.b0 = eqtb[5306].int_;
    mem[p - memmin].hh.UU.U2.b0 = 16;
  } else
    mem[p - memmin].hh.UU.U2.b0 = c / 4096 + 16;
  mem[curlist.tailfield - memmin].hh.rh = p;
  curlist.tailfield = p;
}


/*:1155*/
/*1159:*/
Static Void mathlimitswitch()
{
  if (curlist.headfield != curlist.tailfield) {
    if (mem[curlist.tailfield - memmin].hh.UU.U2.b0 == 17) {
      mem[curlist.tailfield - memmin].hh.UU.U2.b1 = curchr;
      goto _L10;
    }
  }
  printnl(262);
  print(1130L);
  helpptr = 1;
  helpline[0] = 1131;
  error();
_L10: ;
}


/*:1159*/
/*1160:*/
Static Void scandelimiter(p, r)
halfword p;
boolean r;
{
  if (r)
    scantwentysevenbitint();
  else {   /*:404*/
    do {
      getxtoken();
    } while (curcmd == 10 || curcmd == 0);
    switch (curcmd) {

    case 11:
    case 12:
      curval = eqtb[curchr+5573].int_;
      break;

    case 15:
      scantwentysevenbitint();
      break;

    default:
      curval = -1;
      break;
    }
  }
  /*404:*/
  if (curval < 0) {   /*1161:*/
    printnl(262);
    print(1132L);
    helpptr = 6;
    helpline[5] = 1133;
    helpline[4] = 1134;
    helpline[3] = 1135;
    helpline[2] = 1136;
    helpline[1] = 1137;
    helpline[0] = 1138;
    backerror();
    curval = 0;
  }  /*:1161*/
  mem[p - memmin].qqqq.b0 = (curval / 1048576L) & 15;
  mem[p - memmin].qqqq.b1 = (curval / 4096) & 255;
  mem[p - memmin].qqqq.b2 = (curval / 256) & 15;
  mem[p - memmin].qqqq.b3 = curval & 255;
}


/*:1160*/
/*1163:*/
Static Void mathradical()
{
  mem[curlist.tailfield - memmin].hh.rh = getnode(5L);
  curlist.tailfield = mem[curlist.tailfield - memmin].hh.rh;
  mem[curlist.tailfield - memmin].hh.UU.U2.b0 = 24;
  mem[curlist.tailfield - memmin].hh.UU.U2.b1 = 0;
  mem[curlist.tailfield - memmin + 1].hh = emptyfield;
  mem[curlist.tailfield - memmin + 3].hh = emptyfield;
  mem[curlist.tailfield - memmin + 2].hh = emptyfield;
  scandelimiter(curlist.tailfield + 4, true);
  scanmath(curlist.tailfield + 1);
}


/*:1163*/
/*1165:*/
Static Void mathac()
{
  if (curcmd == 45) {   /*1166:*/
    printnl(262);
    print(1139L);
    printesc(523);
    print(1140L);
    helpptr = 2;
    helpline[1] = 1141;
    helpline[0] = 1142;
    error();
  }  /*:1166*/
  mem[curlist.tailfield - memmin].hh.rh = getnode(5L);
  curlist.tailfield = mem[curlist.tailfield - memmin].hh.rh;
  mem[curlist.tailfield - memmin].hh.UU.U2.b0 = 28;
  mem[curlist.tailfield - memmin].hh.UU.U2.b1 = 0;
  mem[curlist.tailfield - memmin + 1].hh = emptyfield;
  mem[curlist.tailfield - memmin + 3].hh = emptyfield;
  mem[curlist.tailfield - memmin + 2].hh = emptyfield;
  mem[curlist.tailfield - memmin + 4].hh.rh = 1;
  scanfifteenbitint();
  mem[curlist.tailfield - memmin + 4].hh.UU.U2.b1 = curval & 255;
  if (curval >= 28672 && (unsigned long)eqtb[5306].int_ < 16)
    mem[curlist.tailfield - memmin + 4].hh.UU.U2.b0 = eqtb[5306].int_;
  else
    mem[curlist.tailfield - memmin + 4].hh.UU.U2.b0 = (curval / 256) & 15;
  scanmath(curlist.tailfield + 1);
}


/*:1165*/
/*1172:*/
Static Void appendchoices()
{
  mem[curlist.tailfield - memmin].hh.rh = newchoice();
  curlist.tailfield = mem[curlist.tailfield - memmin].hh.rh;
  saveptr++;
  savestack[saveptr-1].int_ = 0;
  pushmath(13);
  scanleftbrace();
}


/*:1172*/
/*1174:*/
/*1184:*/
Static halfword finmlist(p)
halfword p;
{
  halfword q;

  if (curlist.auxfield.int_ != 0) {   /*1185:*/
    mem[curlist.auxfield.int_ - memmin + 3].hh.rh = 3;
    mem[curlist.auxfield.int_ - memmin + 3].hh.UU.lh =
      mem[curlist.headfield - memmin].hh.rh;
    if (p == 0)
      q = curlist.auxfield.int_;
    else {
      q = mem[curlist.auxfield.int_ - memmin + 2].hh.UU.lh;
      if (mem[q - memmin].hh.UU.U2.b0 != 30)
	confusion(877);
      mem[curlist.auxfield.int_ - memmin + 2].hh.UU.lh = mem[q - memmin].hh.rh;
      mem[q - memmin].hh.rh = curlist.auxfield.int_;
      mem[curlist.auxfield.int_ - memmin].hh.rh = p;
    }
  }
  /*:1185*/
  else {
    mem[curlist.tailfield - memmin].hh.rh = p;
    q = mem[curlist.headfield - memmin].hh.rh;
  }
  popnest();
  return q;
}


/*:1184*/
Static Void buildchoices()
{
  halfword p;

  unsave();
  p = finmlist(0);
  switch (savestack[saveptr-1].int_) {

  case 0:
    mem[curlist.tailfield - memmin + 1].hh.UU.lh = p;
    break;

  case 1:
    mem[curlist.tailfield - memmin + 1].hh.rh = p;
    break;

  case 2:
    mem[curlist.tailfield - memmin + 2].hh.UU.lh = p;
    break;

  case 3:
    mem[curlist.tailfield - memmin + 2].hh.rh = p;
    saveptr--;
    goto _L10;
    break;
  }
  savestack[saveptr-1].int_++;
  pushmath(13);
  scanleftbrace();
_L10: ;
}


/*:1174*/
/*1176:*/
Static Void subsup()
{
  smallnumber t = 0;
  halfword p = 0;

  if (curlist.tailfield != curlist.headfield) {
    if (mem[curlist.tailfield - memmin].hh.UU.U2.b0 >= 16 &&
	mem[curlist.tailfield - memmin].hh.UU.U2.b0 < 30) {
      p = curlist.tailfield + curcmd - 5;
      t = mem[p - memmin].hh.rh;
    }
  }
  if (p == 0 || t != 0) {   /*1177:*/
    mem[curlist.tailfield - memmin].hh.rh = newnoad();
    curlist.tailfield = mem[curlist.tailfield - memmin].hh.rh;
    p = curlist.tailfield + curcmd - 5;
    if (t != 0) {
      if (curcmd == 7) {
	printnl(262);
	print(1143L);
	helpptr = 1;
	helpline[0] = 1144;
      } else {
	printnl(262);
	print(1145L);
	helpptr = 1;
	helpline[0] = 1146;
      }
      error();
    }
  }  /*:1177*/
  scanmath(p);
}


/*:1176*/
/*1181:*/
Static Void mathfraction()
{
  smallnumber c;

  c = curchr;
  if (curlist.auxfield.int_ != 0) {   /*1183:*/
    if (c >= 3) {
      scandelimiter(29988, false);
      scandelimiter(29988, false);
    }
    if (c % 3 == 0)
      scandimen(false, false, false);
    printnl(262);
    print(1153L);
    helpptr = 3;
    helpline[2] = 1154;
    helpline[1] = 1155;
    helpline[0] = 1156;
    error();
    return;
  }
  /*:1183*/
  curlist.auxfield.int_ = getnode(6L);
  mem[curlist.auxfield.int_ - memmin].hh.UU.U2.b0 = 25;
  mem[curlist.auxfield.int_ - memmin].hh.UU.U2.b1 = 0;
  mem[curlist.auxfield.int_ - memmin + 2].hh.rh = 3;
  mem[curlist.auxfield.int_ - memmin + 2].hh.UU.lh =
    mem[curlist.headfield - memmin].hh.rh;
  mem[curlist.auxfield.int_ - memmin + 3].hh = emptyfield;
  mem[curlist.auxfield.int_ - memmin + 4].qqqq = nulldelimiter;
  mem[curlist.auxfield.int_ - memmin + 5].qqqq = nulldelimiter;
  mem[curlist.headfield - memmin].hh.rh = 0;
  curlist.tailfield = curlist.headfield;
  /*1182:*/
  if (c >= 3) {
    scandelimiter((int)(curlist.auxfield.int_ + 4), false);
    scandelimiter((int)(curlist.auxfield.int_ + 5), false);
  }
  switch (c % 3) {   /*:1182*/

  case 0:
    scandimen(false, false, false);
    mem[curlist.auxfield.int_ - memmin + 1].int_ = curval;
    break;

  case 1:
    mem[curlist.auxfield.int_ - memmin + 1].int_ = 1073741824L;
    break;

  case 2:
    mem[curlist.auxfield.int_ - memmin + 1].int_ = 0;
    break;
  }
}


/*:1181*/
/*1191:*/
Static Void mathleftright()
{
  smallnumber t;
  halfword p;

  t = curchr;
  if (t == 31 && curgroup != 16) {   /*1192:*/
    if (curgroup != 15) {
      offsave();
      return;
    }
    scandelimiter(29988, false);
    printnl(262);
    print(777L);
    printesc(877);
    helpptr = 1;
    helpline[0] = 1157;
    error();
    return;
  }
  /*:1192*/
  p = newnoad();
  mem[p - memmin].hh.UU.U2.b0 = t;
  scandelimiter(p + 1, false);
  if (t == 30) {
    pushmath(16);
    mem[curlist.headfield - memmin].hh.rh = p;
    curlist.tailfield = p;
    return;
  }
  p = finmlist(p);
  unsave();
  mem[curlist.tailfield - memmin].hh.rh = newnoad();
  curlist.tailfield = mem[curlist.tailfield - memmin].hh.rh;
  mem[curlist.tailfield - memmin].hh.UU.U2.b0 = 23;
  mem[curlist.tailfield - memmin + 1].hh.rh = 3;
  mem[curlist.tailfield - memmin + 1].hh.UU.lh = p;
}


/*:1191*/
/*1194:*/
Static Void aftermath()
{   /*:1198*/
  boolean l = false, danger = false;
  long m;
  halfword p, a;
  /*1198:*/
  halfword b;
  scaled w, z, e, q, d, s;
  smallnumber g1, g2;
  halfword r, t;

  /*1195:*/
  if (fontparams[eqtb[3936].hh.rh] < 22 ||
      fontparams[eqtb[3952].hh.rh] < 22 ||
      fontparams[eqtb[3968].hh.rh] < 22) {
    printnl(262);
    print(1158L);
    helpptr = 3;
    helpline[2] = 1159;
    helpline[1] = 1160;
    helpline[0] = 1161;
    error();
    flushmath();
    danger = true;
  } else if (fontparams[eqtb[3937].hh.rh] < 13 ||
	     fontparams[eqtb[3953].hh.rh] < 13 ||
	     fontparams[eqtb[3969].hh.rh] < 13)
  {   /*:1195*/
    printnl(262);
    print(1162L);
    helpptr = 3;
    helpline[2] = 1163;
    helpline[1] = 1164;
    helpline[0] = 1165;
    error();
    flushmath();
    danger = true;
  }
  m = curlist.modefield;
  p = finmlist(0);
  if (curlist.modefield == -m) {   /*1197:*/
    getxtoken();
    if (curcmd != 3) {   /*:1197*/
      printnl(262);
      print(1166L);
      helpptr = 2;
      helpline[1] = 1167;
      helpline[0] = 1168;
      backerror();
    }
    curmlist = p;
    curstyle = 2;
    mlistpenalties = false;
    mlisttohlist();
    a = hpack(mem[29997 - memmin].hh.rh, 0L, 1);
    unsave();
    saveptr--;
    if (savestack[saveptr].int_ == 1)
      l = true;
    danger = false;
    /*1195:*/
    if (fontparams[eqtb[3936].hh.rh] < 22 ||
	fontparams[eqtb[3952].hh.rh] < 22 ||
	fontparams[eqtb[3968].hh.rh] < 22) {
      printnl(262);
      print(1158L);
      helpptr = 3;
      helpline[2] = 1159;
      helpline[1] = 1160;
      helpline[0] = 1161;
      error();
      flushmath();
      danger = true;
    } else if (fontparams[eqtb[3937].hh.rh] < 13 ||
	       fontparams[eqtb[3953].hh.rh] < 13 ||
	       fontparams[eqtb[3969].hh.rh] < 13)
    {   /*:1195*/
      printnl(262);
      print(1162L);
      helpptr = 3;
      helpline[2] = 1163;
      helpline[1] = 1164;
      helpline[0] = 1165;
      error();
      flushmath();
      danger = true;
    }
    m = curlist.modefield;
    p = finmlist(0);
  } else
    a = 0;
  if (m < 0) {   /*1196:*/
    mem[curlist.tailfield - memmin].hh.rh = newmath(eqtb[5830].int_, 0);
    curlist.tailfield = mem[curlist.tailfield - memmin].hh.rh;
    curmlist = p;
    curstyle = 2;
    mlistpenalties = (curlist.modefield > 0);
    mlisttohlist();
    mem[curlist.tailfield - memmin].hh.rh = mem[29997 - memmin].hh.rh;
    while (mem[curlist.tailfield - memmin].hh.rh != 0)
      curlist.tailfield = mem[curlist.tailfield - memmin].hh.rh;
    mem[curlist.tailfield - memmin].hh.rh = newmath(eqtb[5830].int_, 1);
    curlist.tailfield = mem[curlist.tailfield - memmin].hh.rh;
    curlist.auxfield.hh.UU.lh = 1000;
    unsave();
    return;
  }
  /*:1196*/
  if (a == 0) {   /*1197:*/
    getxtoken();
    if (curcmd != 3) {
      printnl(262);
      print(1166L);
      helpptr = 2;
      helpline[1] = 1167;
      helpline[0] = 1168;
      backerror();
    }
  }
  /*:1197*/
  /*1199:*/
  curmlist = p;
  curstyle = 0;
  mlistpenalties = false;
  mlisttohlist();
  p = mem[29997 - memmin].hh.rh;
  adjusttail = 29995;
  b = hpack(p, 0L, 1);
  p = mem[b - memmin + 5].hh.rh;
  t = adjusttail;
  adjusttail = 0;
  w = mem[b - memmin + 1].int_;
  z = eqtb[5843].int_;
  s = eqtb[5844].int_;
  if (a == 0 || danger) {
    e = 0;
    q = 0;
  } else {
    e = mem[a - memmin + 1].int_;
    q = e + fontinfo[parambase[eqtb[3936].hh.rh] + 6].int_;
  }
  if (w + q > z) {   /*1201:*/
    if (e != 0 && (w - totalshrink[0] + q <= z || totalshrink[1] != 0 ||
		   totalshrink[2] != 0 || totalshrink[3] != 0)) {
      freenode(b, 7);
      b = hpack(p, z - q, 0);
    } else {
      e = 0;
      if (w > z) {
	freenode(b, 7);
	b = hpack(p, z, 0);
      }
    }
    w = mem[b - memmin + 1].int_;
  }
  /*:1201*/
  /*1202:*/
  d = half(z - w);
  if (e > 0 && d < e * 2) {
    d = half(z - w - e);
    if (p != 0) {
      if (p < himemmin) {
	if (mem[p - memmin].hh.UU.U2.b0 == 10)
	  d = 0;
      }
    }
  }  /*:1202*/
  /*1203:*/
  mem[curlist.tailfield - memmin].hh.rh = newpenalty(eqtb[5273].int_);
  curlist.tailfield = mem[curlist.tailfield - memmin].hh.rh;
  if (d + s <= eqtb[5842].int_ || l) {
    g1 = 3;
    g2 = 4;
  } else {
    g1 = 5;
    g2 = 6;
  }
  if (l && e == 0) {
    mem[a - memmin + 4].int_ = s;
    appendtovlist(a);
    mem[curlist.tailfield - memmin].hh.rh = newpenalty(10000L);
    curlist.tailfield = mem[curlist.tailfield - memmin].hh.rh;
  } else {
    mem[curlist.tailfield - memmin].hh.rh = newparamglue(g1);
    curlist.tailfield = mem[curlist.tailfield - memmin].hh.rh;
  }
  /*:1203*/
  /*1204:*/
  if (e != 0) {
    r = newkern(z - w - e - d);
    if (l) {
      mem[a - memmin].hh.rh = r;
      mem[r - memmin].hh.rh = b;
      b = a;
      d = 0;
    } else {
      mem[b - memmin].hh.rh = r;
      mem[r - memmin].hh.rh = a;
    }
    b = hpack(b, 0L, 1);
  }
  mem[b - memmin + 4].int_ = s + d;   /*:1204*/
  appendtovlist(b);
  /*1205:*/
  if (a != 0 && e == 0 && !l) {
    mem[curlist.tailfield - memmin].hh.rh = newpenalty(10000L);
    curlist.tailfield = mem[curlist.tailfield - memmin].hh.rh;
    mem[a - memmin + 4].int_ = s + z - mem[a - memmin + 1].int_;
    appendtovlist(a);
    g2 = 0;
  }
  if (t != 29995) {
    mem[curlist.tailfield - memmin].hh.rh = mem[29995 - memmin].hh.rh;
    curlist.tailfield = t;
  }
  mem[curlist.tailfield - memmin].hh.rh = newpenalty(eqtb[5274].int_);
  curlist.tailfield = mem[curlist.tailfield - memmin].hh.rh;
  if (g2 > 0) {   /*:1199*/
    mem[curlist.tailfield - memmin].hh.rh = newparamglue(g2);
    curlist.tailfield = mem[curlist.tailfield - memmin].hh.rh;
  }  /*:1205*/
  resumeafterdisplay();
}


/*:1194*/
/*1200:*/
Static Void resumeafterdisplay()
{
  if (curgroup != 15)
    confusion(1169);
  unsave();
  curlist.pgfield += 3;
  pushnest();
  curlist.modefield = 102;
  curlist.auxfield.hh.UU.lh = 1000;
  if (eqtb[5312].int_ <= 0)
    curlang = 0;
  else if (eqtb[5312].int_ > 255)
    curlang = 0;
  else
    curlang = eqtb[5312].int_;
  curlist.auxfield.hh.rh = curlang;
  curlist.pgfield =
    (normmin(eqtb[5313].int_) * 64 + normmin(eqtb[5314].int_)) * 65536L + curlang;
      /*443:*/
  getxtoken();
  if (curcmd != 10)   /*:443*/
    backinput();
  if (nestptr == 1)
    buildpage();
}


/*:1200*/
/*1211:*/
/*1215:*/
Static Void getrtoken()
{
_L20:
  do {
    gettoken();
  } while (curtok == 2592);
  if (curcs != 0 && curcs <= 2614)
    return;
  printnl(262);
  print(1184L);
  helpptr = 5;
  helpline[4] = 1185;
  helpline[3] = 1186;
  helpline[2] = 1187;
  helpline[1] = 1188;
  helpline[0] = 1189;
  if (curcs == 0)
    backinput();
  curtok = 6709;
  inserror();
  goto _L20;
}


/*:1215*/
/*1229:*/
Static Void trapzeroglue()
{
  if (mem[curval - memmin + 1].int_ != 0 ||
      mem[curval - memmin + 2].int_ != 0 ||
      mem[curval - memmin + 3].int_ != 0)
    return;
  mem[-memmin].hh.rh++;
  deleteglueref((int)curval);
  curval = 0;
}


/*:1229*/
/*1236:*/
Static Void doregistercommand(a)
smallnumber a;
{
  halfword l, q, r, s;
  char p;

  q = curcmd;
  /*1237:*/
  if (q != 89) {
    getxtoken();
    if (curcmd >= 73 && curcmd <= 76) {
      l = curchr;
      p = curcmd - 73;
      goto _L40;
    }
    if (curcmd != 89) {
      printnl(262);
      print(685L);
      printcmdchr(curcmd, curchr);
      print(686L);
      printcmdchr(q, 0);
      helpptr = 1;
      helpline[0] = 1210;
      error();
      goto _L10;
    }
  }
  p = curchr;
  scaneightbitint();
  switch (p) {

  case 0:
    l = curval + 5318;
    break;

  case 1:
    l = curval + 5851;
    break;

  case 2:
    l = curval + 2900;
    break;

  case 3:
    l = curval + 3156;
    break;
  }
_L40:   /*:1237*/
  if (q == 89)
    scanoptionalequals();
  else
    scankeyword(1206);
  aritherror = false;
  if (q < 91) {   /*1238:*/
    if (p < 2) {
      if (p == 0)
	scanint();
      else
	scandimen(false, false, false);
      if (q == 90)
	curval += eqtb[l-1].int_;
    } else {   /*1239:*/
      scanglue(p);
      if (q == 90) {   /*:1239*/
	q = newspec((int)curval);
	r = eqtb[l-1].hh.rh;
	deleteglueref((int)curval);
	mem[q - memmin + 1].int_ += mem[r - memmin + 1].int_;
	if (mem[q - memmin + 2].int_ == 0)
	  mem[q - memmin].hh.UU.U2.b0 = 0;
	if (mem[q - memmin].hh.UU.U2.b0 == mem[r - memmin].hh.UU.U2.b0)
	  mem[q - memmin + 2].int_ += mem[r - memmin + 2].int_;
	else if (mem[q - memmin].hh.UU.U2.b0 < mem[r - memmin].hh.UU.U2.b0 &&
		 mem[r - memmin + 2].int_ != 0) {
	  mem[q - memmin + 2].int_ = mem[r - memmin + 2].int_;
	  mem[q - memmin].hh.UU.U2.b0 = mem[r - memmin].hh.UU.U2.b0;
	}
	if (mem[q - memmin + 3].int_ == 0)
	  mem[q - memmin].hh.UU.U2.b1 = 0;
	if (mem[q - memmin].hh.UU.U2.b1 == mem[r - memmin].hh.UU.U2.b1)
	  mem[q - memmin + 3].int_ += mem[r - memmin + 3].int_;
	else if (mem[q - memmin].hh.UU.U2.b1 < mem[r - memmin].hh.UU.U2.b1 &&
		 mem[r - memmin + 3].int_ != 0) {
	  mem[q - memmin + 3].int_ = mem[r - memmin + 3].int_;
	  mem[q - memmin].hh.UU.U2.b1 = mem[r - memmin].hh.UU.U2.b1;
	}
	curval = q;
      }
    }
  } else {
    /*:1238*/
    scanint();
    if (p < 2) {
      if (q == 91) {
	if (p == 0)
	  curval = multandadd(eqtb[l-1].int_, curval, 0L, 2147483647L);
	else
	  curval = multandadd(eqtb[l-1].int_, curval, 0L, 1073741823L);
      } else
	curval = xovern(eqtb[l-1].int_, curval);
    } else {
      s = eqtb[l-1].hh.rh;
      r = newspec(s);
      if (q == 91) {
	mem[r - memmin + 1].int_ = multandadd(mem[s - memmin + 1].int_,
					      curval, 0L, 1073741823L);
	mem[r - memmin + 2].int_ = multandadd(mem[s - memmin + 2].int_,
					      curval, 0L, 1073741823L);
	mem[r - memmin + 3].int_ = multandadd(mem[s - memmin + 3].int_,
					      curval, 0L, 1073741823L);
      } else {
	mem[r - memmin + 1].int_ = xovern(mem[s - memmin + 1].int_, curval);
	mem[r - memmin + 2].int_ = xovern(mem[s - memmin + 2].int_, curval);
	mem[r - memmin + 3].int_ = xovern(mem[s - memmin + 3].int_, curval);
      }
      curval = r;
    }
  }
  /*1240:*/
  /*:1240*/
  if (aritherror) {
    printnl(262);
    print(1207L);
    helpptr = 2;
    helpline[1] = 1208;
    helpline[0] = 1209;
    if (p >= 2)
      deleteglueref((int)curval);
    error();
    goto _L10;
  }
  if (p < 2) {
    if (a >= 4)
      geqworddefine(l, curval);
    else
      eqworddefine(l, curval);
  } else {
    trapzeroglue();
    if (a >= 4)
      geqdefine(l, 117, (int)curval);
    else
      eqdefine(l, 117, (int)curval);
  }
_L10: ;
}


/*:1236*/
/*1243:*/
Static Void alteraux()
{
  halfword c;

  if (curchr != abs(curlist.modefield)) {
    reportillegalcase();
    return;
  }
  c = curchr;
  scanoptionalequals();
  if (c == 1) {
    scandimen(false, false, false);
    curlist.auxfield.int_ = curval;
    return;
  }
  scanint();
  if (curval > 0 && curval <= 32767) {
    curlist.auxfield.hh.UU.lh = curval;
    return;
  }
  printnl(262);
  print(1213L);
  helpptr = 1;
  helpline[0] = 1214;
  interror(curval);
}


/*:1243*/
/*1244:*/
Static Void alterprevgraf()
{
  char p;

  nest[nestptr] = curlist;
  p = nestptr;
  while (abs(nest[p].modefield) != 1)
    p--;
  scanoptionalequals();
  scanint();
  if (curval >= 0) {
    nest[p].pgfield = curval;
    curlist = nest[nestptr];
    return;
  }
  printnl(262);
  print(955L);
  printesc(532);
  helpptr = 1;
  helpline[0] = 1215;
  interror(curval);
}


/*:1244*/
/*1245:*/
Static Void alterpagesofar()
{
  char c;

  c = curchr;
  scanoptionalequals();
  scandimen(false, false, false);
  pagesofar[c] = curval;
}


/*:1245*/
/*1246:*/
Static Void alterinteger()
{
  char c;

  c = curchr;
  scanoptionalequals();
  scanint();
  if (c == 0)
    deadcycles = curval;
  else
    insertpenalties = curval;
}


/*:1246*/
/*1247:*/
Static Void alterboxdimen()
{
  smallnumber c;
  eightbits b;

  c = curchr;
  scaneightbitint();
  b = curval;
  scanoptionalequals();
  scandimen(false, false, false);
  if (eqtb[b+3677].hh.rh != 0)
    mem[eqtb[b+3677].hh.rh + c - memmin].int_ = curval;
}


/*:1247*/
/*1257:*/
Static Void newfont(a)
smallnumber a;
{
  halfword u;
  scaled s;
  internalfontnumber f;
  strnumber t;
  char oldsetting;
  strnumber flushablestring;
  internalfontnumber FORLIM;

  if (jobname == 0)
    openlogfile();
  getrtoken();
  u = curcs;
  if (u >= 514)
    t = hash[u-514].rh;
  else if (u >= 257) {
    if (u == 513)
      t = 1219;
    else
      t = u - 257;
  } else {
    oldsetting = selector;
    selector = 21;
    print(1219L);
    print(u - 1L);
    selector = oldsetting;
    if (poolptr + 1 > poolsize)
      overflow(257, (long)(poolsize - initpoolptr));
    t = makestring();
  }
  if (a >= 4)
    geqdefine(u, 87, 0);
  else
    eqdefine(u, 87, 0);
  scanoptionalequals();
  scanfilename();   /*1258:*/
  nameinprogress = true;
  if (scankeyword(1220)) {   /*1259:*/
    scandimen(false, false, false);
    s = curval;
    if (s <= 0 || s >= 134217728L) {
      printnl(262);
      print(1222L);
      printscaled(s);
      print(1223L);
      helpptr = 2;
      helpline[1] = 1224;
      helpline[0] = 1225;
      error();
      s = 655360;
    }
  }
  /*:1259*/
  else if (scankeyword(1221)) {
    scanint();
    s = -curval;
    if (curval <= 0 || curval > 32768L) {
      printnl(262);
      print(552L);
      helpptr = 1;
      helpline[0] = 553;
      interror(curval);
      s = -1000;
    }
  } else
    s = -1000;
  nameinprogress = false;   /*:1258*/
  /*1260:*/
  flushablestring = strptr - 1;
  FORLIM = fontptr;
  for (f = 1; f <= FORLIM; f++) {
    if (streqstr(fontname[f], curname) & streqstr(fontarea[f], curarea))
    {   /*:1260*/
      if (curname == flushablestring) {
	strptr--;
	poolptr = strstart[strptr];
	curname = fontname[f];
      }
      if (s > 0) {
	if (s == fontsize[f])
	  goto _L50;
      } else if (fontsize[f] == xnoverd(fontdsize[f], -s, 1000L))
	goto _L50;
    }
  }
  f = readfontinfo(u, curname, curarea, s);
_L50:
  eqtb[u-1].hh.rh = f;
  eqtb[f+2623] = eqtb[u-1];
  hash[f+2110].rh = t;
}


/*:1257*/
/*1265:*/
Static Void newinteraction()
{
  println();
  interaction = curchr;
  /*75:*/
  if (interaction == 0)
    selector = 16;
  else {
    selector = 17;
    /*:75*/
  }
  if (logopened)
    selector += 2;
}


/*:1265*/
Static Void prefixedcommand()
{
  smallnumber a = 0;
  internalfontnumber f;
  halfword j;
  fontindex k;
  halfword p, q;
  long n;
  boolean e;

  while (curcmd == 93) {
    if (!((a / curchr) & 1))
      a += curchr;
    /*404:*/
    do {
      getxtoken();
      /*:404*/
    } while (curcmd == 10 || curcmd == 0);
    if (curcmd > 70)   /*1212:*/
      continue;
    /*:1212*/
    printnl(262);
    print(1179L);
    printcmdchr(curcmd, curchr);
    printchar(39);
    helpptr = 1;
    helpline[0] = 1180;
    backerror();
    goto _L10;
  }
  /*1213:*/
  if (curcmd != 97 && (a & 3) != 0) {
    printnl(262);
    print(685L);
    printesc(1171);
    print(1181L);
    printesc(1172);
    print(1182L);
    printcmdchr(curcmd, curchr);
    printchar(39);
    helpptr = 1;
    helpline[0] = 1183;
    error();
  }  /*:1213*/
  /*1214:*/
  if (eqtb[5305].int_ != 0) {
    if (eqtb[5305].int_ < 0) {
      if (a >= 4)
	a -= 4;
    } else {
      if (a < 4)
	a += 4;
    }
  }
  /*:1214*/
  switch (curcmd) {   /*1217:*/

  case 87:
    if (a >= 4)
      geqdefine(3934, 120, curchr);
    else
      eqdefine(3934, 120, curchr);
    break;

  /*:1217*/
  /*1218:*/
  case 97:   /*:1218*/
    if ((curchr & 1) && a < 4 && eqtb[5305].int_ >= 0)
      a += 4;
    e = (curchr >= 2);
    getrtoken();
    p = curcs;
    q = scantoks(true, e);
    if (a >= 4)
      geqdefine(p, (a & 3) + 111, defref);
    else
      eqdefine(p, (a & 3) + 111, defref);
    break;
    /*1221:*/

  case 94:   /*:1221*/
    n = curchr;
    getrtoken();
    p = curcs;
    if (n == 0) {
      do {
	gettoken();
      } while (curcmd == 10);
      if (curtok == 3133) {
	gettoken();
	if (curcmd == 10)
	  gettoken();
      }
    } else {
      gettoken();
      q = curtok;
      gettoken();
      backinput();
      curtok = q;
      backinput();
    }
    if (curcmd >= 111)
      mem[curchr - memmin].hh.UU.lh++;
    if (a >= 4)
      geqdefine(p, curcmd, curchr);
    else
      eqdefine(p, curcmd, curchr);
    break;
    /*1224:*/

  case 95:   /*:1224*/
    n = curchr;
    getrtoken();
    p = curcs;
    if (a >= 4)
      geqdefine(p, 0, 256);
    else
      eqdefine(p, 0, 256);
    scanoptionalequals();
    switch (n) {

    case 0:
      scancharnum();
      if (a >= 4)
	geqdefine(p, 68, (int)curval);
      else
	eqdefine(p, 68, (int)curval);
      break;

    case 1:
      scanfifteenbitint();
      if (a >= 4)
	geqdefine(p, 69, (int)curval);
      else
	eqdefine(p, 69, (int)curval);
      break;

    default:
      scaneightbitint();
      switch (n) {

      case 2:
	if (a >= 4)
	  geqdefine(p, 73, (int)(curval + 5318));
	else
	  eqdefine(p, 73, (int)(curval + 5318));
	break;

      case 3:
	if (a >= 4)
	  geqdefine(p, 74, (int)(curval + 5851));
	else
	  eqdefine(p, 74, (int)(curval + 5851));
	break;

      case 4:
	if (a >= 4)
	  geqdefine(p, 75, (int)(curval + 2900));
	else
	  eqdefine(p, 75, (int)(curval + 2900));
	break;

      case 5:
	if (a >= 4)
	  geqdefine(p, 76, (int)(curval + 3156));
	else
	  eqdefine(p, 76, (int)(curval + 3156));
	break;

      case 6:
	if (a >= 4)
	  geqdefine(p, 72, (int)(curval + 3422));
	else
	  eqdefine(p, 72, (int)(curval + 3422));
	break;
      }
      break;
    }
    break;
    /*1225:*/

  case 96:
    scanint();
    n = curval;
    if (!scankeyword(842)) {
      printnl(262);
      print(1073L);
      helpptr = 2;
      helpline[1] = 1200;
      helpline[0] = 1201;
      error();
    }
    getrtoken();
    p = curcs;
    readtoks(n, p);
    if (a >= 4)
      geqdefine(p, 111, (int)curval);
    else
      eqdefine(p, 111, (int)curval);
    break;

  /*:1225*/
  /*1226:*/
  case 71:
  case 72:
    q = curcs;
    if (curcmd == 71) {
      scaneightbitint();
      p = curval + 3422;
    } else
      p = curchr;
    scanoptionalequals();   /*404:*/
    do {
      getxtoken();   /*:404*/
    } while (curcmd == 10 || curcmd == 0);
    if (curcmd != 1) {   /*1227:*/
      if (curcmd == 71) {
	scaneightbitint();
	curcmd = 72;
	curchr = curval + 3422;
      }
      if (curcmd == 72) {
	q = eqtb[curchr-1].hh.rh;
	if (q == 0) {
	  if (a >= 4)
	    geqdefine(p, 101, 0);
	  else
	    eqdefine(p, 101, 0);
	} else {
	  mem[q - memmin].hh.UU.lh++;
	  if (a >= 4)
	    geqdefine(p, 111, q);
	  else
	    eqdefine(p, 111, q);
	}
	goto _L30;
      }
    }
    /*:1227*/
    backinput();
    curcs = q;
    q = scantoks(false, false);
    if (mem[defref - memmin].hh.rh == 0) {
      if (a >= 4)
	geqdefine(p, 101, 0);
      else
	eqdefine(p, 101, 0);
      mem[defref - memmin].hh.rh = avail;
      avail = defref;
      /*dynused:=dynused-1;*/
    } else {
      if (p == 3413) {
	mem[q - memmin].hh.rh = getavail();
	q = mem[q - memmin].hh.rh;
	mem[q - memmin].hh.UU.lh = 637;
	q = getavail();
	mem[q - memmin].hh.UU.lh = 379;
	mem[q - memmin].hh.rh = mem[defref - memmin].hh.rh;
	mem[defref - memmin].hh.rh = q;
      }
      if (a >= 4)
	geqdefine(p, 111, defref);
      else
	eqdefine(p, 111, defref);
    }
    break;

  /*:1226*/
  /*1228:*/
  case 73:
    p = curchr;
    scanoptionalequals();
    scanint();
    if (a >= 4)
      geqworddefine(p, curval);
    else
      eqworddefine(p, curval);
    break;

  case 74:
    p = curchr;
    scanoptionalequals();
    scandimen(false, false, false);
    if (a >= 4)
      geqworddefine(p, curval);
    else
      eqworddefine(p, curval);
    break;

  case 75:
  case 76:
    p = curchr;
    n = curcmd;
    scanoptionalequals();
    if (n == 76)
      scanglue(3);
    else
      scanglue(2);
    trapzeroglue();
    if (a >= 4)
      geqdefine(p, 117, (int)curval);
    else
      eqdefine(p, 117, (int)curval);
    break;

  /*:1228*/
  /*1232:*/
  case 85:   /*:1232*/
    /*1233:*/
    if (curchr == 3983)
      n = 15;
    else if (curchr == 5007)
      n = 32768L;
    else if (curchr == 4751)
      n = 32767;
    else if (curchr == 5574)
      n = 16777215L;
    else
      n = 255;   /*:1233*/
    p = curchr;
    scancharnum();
    p += curval;
    scanoptionalequals();
    scanint();
    if (curval < 0 && p < 5574 || curval > n) {
      printnl(262);
      print(1202L);
      printint(curval);
      if (p < 5574)
	print(1203L);
      else
	print(1204L);
      printint(n);
      helpptr = 1;
      helpline[0] = 1205;
      error();
      curval = 0;
    }
    if (p < 5007) {
      if (a >= 4)
	geqdefine(p, 120, (int)curval);
      else
	eqdefine(p, 120, (int)curval);
    } else if (p < 5574) {
      if (a >= 4)
	geqdefine(p, 120, (int)curval);
      else
	eqdefine(p, 120, (int)curval);
    } else if (a >= 4)
      geqworddefine(p, curval);
    else
      eqworddefine(p, curval);
    break;
    /*1234:*/

  case 86:
    p = curchr;
    scanfourbitint();
    p += curval;
    scanoptionalequals();
    scanfontident();
    if (a >= 4)
      geqdefine(p, 120, (int)curval);
    else
      eqdefine(p, 120, (int)curval);
    break;

  /*:1234*/
  /*1235:*/
  case 89:
  case 90:
  case 91:
  case 92:
    doregistercommand(a);
    break;

  /*:1235*/
  /*1241:*/
  case 98:
    scaneightbitint();
    if (a >= 4)
      n = curval + 256;
    else
      n = curval;
    scanoptionalequals();
    if (setboxallowed)
      scanbox(n + 1073741824L);
    else {
      printnl(262);
      print(680L);
      printesc(536);
      helpptr = 2;
      helpline[1] = 1211;
      helpline[0] = 1212;
      error();
    }
    break;

  /*:1241*/
  /*1242:*/
  case 79:
    alteraux();
    break;

  case 80:
    alterprevgraf();
    break;

  case 81:
    alterpagesofar();
    break;

  case 82:
    alterinteger();
    break;

  case 83:
    alterboxdimen();
    break;

  /*:1242*/
  /*1248:*/
  case 84:
    scanoptionalequals();
    scanint();
    n = curval;
    if (n <= 0)
      p = 0;
    else {
      p = getnode(n * 2 + 1);
      mem[p - memmin].hh.UU.lh = n;
      for (j = 1; j <= n; j++) {
	scandimen(false, false, false);
	mem[p + j * 2 - memmin - 1].int_ = curval;
	scandimen(false, false, false);
	mem[p + j * 2 - memmin].int_ = curval;
      }
    }
    if (a >= 4)
      geqdefine(3412, 118, p);
    else
      eqdefine(3412, 118, p);
    break;

  /*:1248*/
  /*1252:*/
  case 99:
    if (curchr == 1) {
      newpatterns();
      goto _L30;
/* p2c: tex.p: Note: Deleting unreachable code [255] */
    } else {
      newhyphexceptions();
      goto _L30;
    }
    break;

  /*:1252*/
  /*1253:*/
  case 77:
    findfontdimen(true);
    k = curval;
    scanoptionalequals();
    scandimen(false, false, false);
    fontinfo[k].int_ = curval;
    break;

  case 78:
    n = curchr;
    scanfontident();
    f = curval;
    scanoptionalequals();
    scanint();
    if (n == 0)
      hyphenchar[f] = curval;
    else
      skewchar[f] = curval;
    break;

  /*:1253*/
  /*1256:*/
  case 88:
    newfont(a);
    break;

  /*:1256*/
  /*1264:*/
  case 100:
    newinteraction();
    break;

  /*:1264*/
  default:
    confusion(1178);
    break;
  }
_L30:   /*1269:*/
  if (aftertoken != 0) {   /*:1269*/
    curtok = aftertoken;
    backinput();
    aftertoken = 0;
  }
_L10: ;
}


/*:1211*/
/*1270:*/
Static Void doassignments()
{
  while (true) {   /*404:*/
    do {
      getxtoken();   /*:404*/
    } while (curcmd == 10 || curcmd == 0);
    if (curcmd <= 70)
      goto _L10;
    setboxallowed = false;
    prefixedcommand();
    setboxallowed = true;
  }
_L10: ;
}


/*:1270*/
/*1275:*/
Static Void openorclosein()
{
  char c;
  char n;

  c = curchr;
  scanfourbitint();
  n = curval;
  if (readopen[n] != 2) {
    aclose(&readfile[n]);
    readopen[n] = 2;
  }
  if (c == 0)
    return;
  scanoptionalequals();
  scanfilename();
  if (curext == 338)
    curext = 791;
  packfilename(curname, curarea, curext);
  if (aopenin(&readfile[n]))
    readopen[n] = 1;
}


/*:1275*/
/*1279:*/
Static Void issuemessage()
{
  char oldsetting;
  char c;
  strnumber s;

  c = curchr;
  mem[29988 - memmin].hh.rh = scantoks(false, true);
  oldsetting = selector;
  selector = 21;
  tokenshow(defref);
  selector = oldsetting;
  flushlist(defref);
  if (poolptr + 1 > poolsize)
    overflow(257, (long)(poolsize - initpoolptr));
  s = makestring();
  if (c == 0) {   /*1280:*/
    if (termoffset + strstart[s+1] - strstart[s] > maxprintline - 2)
      println();
    else if (termoffset > 0 || fileoffset > 0)
      printchar(32);
    slowprint((long)s);
    fflush(termout.f);
    P_ioresult = 0;
  }
  /*:1280*/
  else {
    printnl(262);
    print(338L);
    slowprint((long)s);
    if (eqtb[3420].hh.rh != 0)
      useerrhelp = true;
    else if (longhelpseen) {
      helpptr = 1;
      helpline[0] = 1232;
    } else {
      if (interaction < 3)
	longhelpseen = true;
      helpptr = 4;
      helpline[3] = 1233;
      helpline[2] = 1234;
      helpline[1] = 1235;
      helpline[0] = 1236;
    }
    error();
    useerrhelp = false;
  }
  /*1283:*/
  /*:1283*/
  strptr--;
  poolptr = strstart[strptr];
}


/*:1279*/
/*1288:*/
Static Void shiftcase()
{
  halfword b, p, t;
  eightbits c;

  b = curchr;
  scantoks(false, false);
/* p2c: tex.p: Note: Eliminated unused assignment statement [338] */
  p = mem[defref - memmin].hh.rh;
  while (p != 0) {   /*1289:*/
    t = mem[p - memmin].hh.UU.lh;
    if (t < 4352) {
      c = t & 255;
      if (eqtb[b + c - 1].hh.rh != 0)
	mem[p - memmin].hh.UU.lh = t - c + eqtb[b + c - 1].hh.rh;
    }  /*:1289*/
    p = mem[p - memmin].hh.rh;
  }
  begintokenlist(mem[defref - memmin].hh.rh, 3);
  mem[defref - memmin].hh.rh = avail;
  avail = defref;   /*dynused:=dynused-1;*/
}


/*:1288*/
/*1293:*/
Static Void showwhatever()
{
  halfword p;

  switch (curchr) {

  case 3:
    begindiagnostic();
    showactivities();
    break;

  case 1:   /*1296:*/
    scaneightbitint();
    begindiagnostic();
    printnl(1254);
    printint(curval);
    printchar(61);
    if (eqtb[curval+3677].hh.rh == 0)
      print(410L);
    else
      showbox(eqtb[curval+3677].hh.rh);
    break;
    /*:1296*/

  case 0:   /*1294:*/
    gettoken();
    printnl(1248);
    if (curcs != 0) {
      sprintcs(curcs);
      printchar(61);
    }
    printmeaning();
    goto _L50;
    break;
    /*:1294*/
    /*1297:*/

  default:
    p = thetoks();
    printnl(1248);
    tokenshow(29997);
    flushlist(mem[29997 - memmin].hh.rh);
    goto _L50;   /*:1297*/
    break;
  }
  /*1298:*/
  enddiagnostic(true);
  printnl(262);
  print(1255L);
  if (selector == 19) {
    if (eqtb[5291].int_ <= 0) {
      selector = 17;
      print(1256L);
      selector = 19;
    }  /*:1298*/
  }
_L50:
  if (interaction < 3) {
    helpptr = 0;
    errorcount--;
  } else if (eqtb[5291].int_ > 0) {
    helpptr = 3;
    helpline[2] = 1243;
    helpline[1] = 1244;
    helpline[0] = 1245;
  } else {
    helpptr = 5;
    helpline[4] = 1243;
    helpline[3] = 1244;
    helpline[2] = 1245;
    helpline[1] = 1246;
    helpline[0] = 1247;
  }
  error();
}


/*:1293*/
/*1302:*/
Static Void storefmtfile()
{   /*1304:*/
  long j, k, l;
  halfword p = 0;
  halfword q;
  long x = 0;
  fourquarters w;
  long FORLIM;
  halfword FORLIM1;

  if (saveptr != 0) {
    printnl(262);
    print(1258L);
    helpptr = 1;
    helpline[0] = 1259;
    if (interaction == 3)
      interaction = 2;
    if (logopened)
      error();
    /*if interaction>0 then debughelp;*/
    history = 3;
    jumpout();
  }  /*:1304*/
  /*1328:*/
  selector = 21;
  print(1272L);
  print((long)jobname);
  printchar(32);
  printint(eqtb[5285].int_);
  printchar(46);
  printint(eqtb[5284].int_);
  printchar(46);
  printint(eqtb[5283].int_);
  printchar(41);
  if (interaction == 0)
    selector = 18;
  else
    selector = 19;
  if (poolptr + 1 > poolsize)
    overflow(257, (long)(poolsize - initpoolptr));
  formatident = makestring();
  packjobname(786);
  while (!wopenout(&fmtfile))
    promptfilename(1273, 786);
  printnl(1274);
  slowprint((long)wmakenamestring(&fmtfile));
  strptr--;
  poolptr = strstart[strptr];
  printnl(338);   /*:1328*/
  slowprint((long)formatident);   /*1307:*/
  GETFBUF(fmtfile.f, memoryword).int_ = 504454778L;
  PUT(fmtfile.f, memoryword);
  GETFBUF(fmtfile.f, memoryword).int_ = 0;
  PUT(fmtfile.f, memoryword);
  GETFBUF(fmtfile.f, memoryword).int_ = 30000;
  PUT(fmtfile.f, memoryword);
  GETFBUF(fmtfile.f, memoryword).int_ = 6106;
  PUT(fmtfile.f, memoryword);
  GETFBUF(fmtfile.f, memoryword).int_ = 1777;
  PUT(fmtfile.f, memoryword);
  GETFBUF(fmtfile.f, memoryword).int_ = 307;
  PUT(fmtfile.f, memoryword);   /*:1307*/
  /*1309:*/
  GETFBUF(fmtfile.f, memoryword).int_ = poolptr;
  PUT(fmtfile.f, memoryword);
  GETFBUF(fmtfile.f, memoryword).int_ = strptr;
  PUT(fmtfile.f, memoryword);
  FORLIM = strptr;
  for (k = 0; k <= FORLIM; k++) {
    GETFBUF(fmtfile.f, memoryword).int_ = strstart[k];
    PUT(fmtfile.f, memoryword);
  }
  k = 0;
  while (k + 4 < poolptr) {
    w.b0 = strpool[k];
    w.b1 = strpool[k+1];
    w.b2 = strpool[k+2];
    w.b3 = strpool[k+3];
    GETFBUF(fmtfile.f, memoryword).qqqq = w;
    PUT(fmtfile.f, memoryword);
    k += 4;
  }
  k = poolptr - 4;
  w.b0 = strpool[k];
  w.b1 = strpool[k+1];
  w.b2 = strpool[k+2];
  w.b3 = strpool[k+3];
  GETFBUF(fmtfile.f, memoryword).qqqq = w;
  PUT(fmtfile.f, memoryword);
  println();
  printint((long)strptr);
  print(1260L);   /*:1309*/
  printint((long)poolptr);   /*1311:*/
  sortavail();
  varused = 0;
  GETFBUF(fmtfile.f, memoryword).int_ = lomemmax;
  PUT(fmtfile.f, memoryword);
  GETFBUF(fmtfile.f, memoryword).int_ = rover;
  PUT(fmtfile.f, memoryword);
  q = rover;
  do {
    for (k = p; k <= q + 1; k++)
      fwrite(&mem[k - memmin], sizeof(memoryword), 1, fmtfile.f);
    x += q - p + 2;
    varused += q - p;
    p = q + mem[q - memmin].hh.UU.lh;
    q = mem[q - memmin + 1].hh.rh;
  } while (q != rover);
  varused += lomemmax - p;
  dynused = memend - himemmin + 1;
  FORLIM = lomemmax;
  for (k = p; k <= FORLIM; k++)
    fwrite(&mem[k - memmin], sizeof(memoryword), 1, fmtfile.f);
  x += lomemmax - p + 1;
  GETFBUF(fmtfile.f, memoryword).int_ = himemmin;
  PUT(fmtfile.f, memoryword);
  GETFBUF(fmtfile.f, memoryword).int_ = avail;
  PUT(fmtfile.f, memoryword);
  FORLIM = memend;
  for (k = himemmin; k <= FORLIM; k++)
    fwrite(&mem[k - memmin], sizeof(memoryword), 1, fmtfile.f);
  x += memend - himemmin + 1;
  p = avail;
  while (p != 0) {
    dynused--;
    p = mem[p - memmin].hh.rh;
  }
  GETFBUF(fmtfile.f, memoryword).int_ = varused;
  PUT(fmtfile.f, memoryword);
  GETFBUF(fmtfile.f, memoryword).int_ = dynused;
  PUT(fmtfile.f, memoryword);
  println();
  printint(x);
  print(1261L);
  printint(varused);
  printchar(38);   /*:1311*/
  printint(dynused);
  /*1313:*/
  /*1315:*/
  k = 1;
  do {
    j = k;
    while (j < 5262) {
      if (eqtb[j-1].hh.rh == eqtb[j].hh.rh &&
	  eqtb[j-1].hh.UU.U2.b0 == eqtb[j].hh.UU.U2.b0 &&
	  eqtb[j-1].hh.UU.U2.b1 == eqtb[j].hh.UU.U2.b1)
	goto _L41;
      j++;
    }
    l = 5263;
    goto _L31;
_L41:
    j++;
    l = j;
    while (j < 5262) {
      if (eqtb[j-1].hh.rh != eqtb[j].hh.rh ||
	  eqtb[j-1].hh.UU.U2.b0 != eqtb[j].hh.UU.U2.b0 ||
	  eqtb[j-1].hh.UU.U2.b1 != eqtb[j].hh.UU.U2.b1)
	goto _L31;
      j++;
    }
_L31:
    GETFBUF(fmtfile.f, memoryword).int_ = l - k;
    PUT(fmtfile.f, memoryword);
    while (k < l) {
      fwrite(&eqtb[k-1], sizeof(memoryword), 1, fmtfile.f);
      k++;
    }
    k = j + 1;
    GETFBUF(fmtfile.f, memoryword).int_ = k - l;
    PUT(fmtfile.f, memoryword);   /*:1315*/
  } while (k != 5263);
  /*1316:*/
  do {
    j = k;
    while (j < 6106) {
      if (eqtb[j-1].int_ == eqtb[j].int_)
	goto _L42;
      j++;
    }
    l = 6107;
    goto _L32;
_L42:
    j++;
    l = j;
    while (j < 6106) {
      if (eqtb[j-1].int_ != eqtb[j].int_)
	goto _L32;
      j++;
    }
_L32:
    GETFBUF(fmtfile.f, memoryword).int_ = l - k;
    PUT(fmtfile.f, memoryword);
    while (k < l) {
      fwrite(&eqtb[k-1], sizeof(memoryword), 1, fmtfile.f);
      k++;
    }
    k = j + 1;
    GETFBUF(fmtfile.f, memoryword).int_ = k - l;
    PUT(fmtfile.f, memoryword);   /*:1316*/
  } while (k <= 6106);
  GETFBUF(fmtfile.f, memoryword).int_ = parloc;
  PUT(fmtfile.f, memoryword);
  GETFBUF(fmtfile.f, memoryword).int_ = writeloc;
  PUT(fmtfile.f, memoryword);
  /*1318:*/
  GETFBUF(fmtfile.f, memoryword).int_ = hashused;
  PUT(fmtfile.f, memoryword);
  cscount = 2613 - hashused;
  FORLIM1 = hashused;
  for (p = 514; p <= FORLIM1; p++) {
    if (hash[p-514].rh != 0) {
      GETFBUF(fmtfile.f, memoryword).int_ = p;
      PUT(fmtfile.f, memoryword);
      GETFBUF(fmtfile.f, memoryword).hh = hash[p-514];
      PUT(fmtfile.f, memoryword);
      cscount++;
    }
  }
  for (p = hashused - 513; p <= 2366; p++) {
    GETFBUF(fmtfile.f, memoryword).hh = hash[p];
    PUT(fmtfile.f, memoryword);
  }
  GETFBUF(fmtfile.f, memoryword).int_ = cscount;
  PUT(fmtfile.f, memoryword);
  println();
  printint(cscount);   /*:1318*/
  /*:1313*/
  print(1262L);
  /*1320:*/
  GETFBUF(fmtfile.f, memoryword).int_ = fmemptr;
  PUT(fmtfile.f, memoryword);
  FORLIM = fmemptr;
  for (k = 0; k < FORLIM; k++)
    fwrite(&fontinfo[k], sizeof(memoryword), 1, fmtfile.f);
  GETFBUF(fmtfile.f, memoryword).int_ = fontptr;
  PUT(fmtfile.f, memoryword);
  FORLIM = fontptr;
  for (k = 0; k <= FORLIM; k++) {   /*1322:*/
    GETFBUF(fmtfile.f, memoryword).qqqq = fontcheck[k];
    PUT(fmtfile.f, memoryword);
    GETFBUF(fmtfile.f, memoryword).int_ = fontsize[k];
    PUT(fmtfile.f, memoryword);
    GETFBUF(fmtfile.f, memoryword).int_ = fontdsize[k];
    PUT(fmtfile.f, memoryword);
    GETFBUF(fmtfile.f, memoryword).int_ = fontparams[k];
    PUT(fmtfile.f, memoryword);
    GETFBUF(fmtfile.f, memoryword).int_ = hyphenchar[k];
    PUT(fmtfile.f, memoryword);
    GETFBUF(fmtfile.f, memoryword).int_ = skewchar[k];
    PUT(fmtfile.f, memoryword);
    GETFBUF(fmtfile.f, memoryword).int_ = fontname[k];
    PUT(fmtfile.f, memoryword);
    GETFBUF(fmtfile.f, memoryword).int_ = fontarea[k];
    PUT(fmtfile.f, memoryword);
    GETFBUF(fmtfile.f, memoryword).int_ = fontbc[k];
    PUT(fmtfile.f, memoryword);
    GETFBUF(fmtfile.f, memoryword).int_ = fontec[k];
    PUT(fmtfile.f, memoryword);
    GETFBUF(fmtfile.f, memoryword).int_ = charbase[k];
    PUT(fmtfile.f, memoryword);
    GETFBUF(fmtfile.f, memoryword).int_ = widthbase[k];
    PUT(fmtfile.f, memoryword);
    GETFBUF(fmtfile.f, memoryword).int_ = heightbase[k];
    PUT(fmtfile.f, memoryword);
    GETFBUF(fmtfile.f, memoryword).int_ = depthbase[k];
    PUT(fmtfile.f, memoryword);
    GETFBUF(fmtfile.f, memoryword).int_ = italicbase[k];
    PUT(fmtfile.f, memoryword);
    GETFBUF(fmtfile.f, memoryword).int_ = ligkernbase[k];
    PUT(fmtfile.f, memoryword);
    GETFBUF(fmtfile.f, memoryword).int_ = kernbase[k];
    PUT(fmtfile.f, memoryword);
    GETFBUF(fmtfile.f, memoryword).int_ = extenbase[k];
    PUT(fmtfile.f, memoryword);
    GETFBUF(fmtfile.f, memoryword).int_ = parambase[k];
    PUT(fmtfile.f, memoryword);
    GETFBUF(fmtfile.f, memoryword).int_ = fontglue[k];
    PUT(fmtfile.f, memoryword);
    GETFBUF(fmtfile.f, memoryword).int_ = bcharlabel[k];
    PUT(fmtfile.f, memoryword);
    GETFBUF(fmtfile.f, memoryword).int_ = fontbchar[k];
    PUT(fmtfile.f, memoryword);
    GETFBUF(fmtfile.f, memoryword).int_ = fontfalsebchar[k];
    PUT(fmtfile.f, memoryword);
    printnl(1265);
    printesc(hash[k+2110].rh);
    printchar(61);
    printfilename((long)fontname[k], (long)fontarea[k], 338L);
    if (fontsize[k] != fontdsize[k]) {
      print(741L);
      printscaled(fontsize[k]);
      print(397L);
    }
  }
  /*:1322*/
  println();
  printint(fmemptr - 7L);
  print(1263L);
  printint((long)fontptr);
  print(1264L);
  if (fontptr != 1)   /*:1320*/
    printchar(115);
  /*1324:*/
  GETFBUF(fmtfile.f, memoryword).int_ = hyphcount;
  PUT(fmtfile.f, memoryword);
  for (k = 0; k <= 307; k++) {
    if (hyphword[k] != 0) {
      GETFBUF(fmtfile.f, memoryword).int_ = k;
      PUT(fmtfile.f, memoryword);
      GETFBUF(fmtfile.f, memoryword).int_ = hyphword[k];
      PUT(fmtfile.f, memoryword);
      GETFBUF(fmtfile.f, memoryword).int_ = hyphlist[k];
      PUT(fmtfile.f, memoryword);
    }
  }
  println();
  printint((long)hyphcount);
  print(1266L);
  if (hyphcount != 1)
    printchar(115);
  if (trienotready)
    inittrie();
  GETFBUF(fmtfile.f, memoryword).int_ = triemax;
  PUT(fmtfile.f, memoryword);
  FORLIM = triemax;
  for (k = 0; k <= FORLIM; k++) {
    GETFBUF(fmtfile.f, memoryword).hh = trie[k];
    PUT(fmtfile.f, memoryword);
  }
  GETFBUF(fmtfile.f, memoryword).int_ = trieopptr;
  PUT(fmtfile.f, memoryword);
  FORLIM = trieopptr;
  for (k = 0; k < FORLIM; k++) {
    GETFBUF(fmtfile.f, memoryword).int_ = hyfdistance[k];
    PUT(fmtfile.f, memoryword);
    GETFBUF(fmtfile.f, memoryword).int_ = hyfnum[k];
    PUT(fmtfile.f, memoryword);
    GETFBUF(fmtfile.f, memoryword).int_ = hyfnext[k];
    PUT(fmtfile.f, memoryword);
  }
  printnl(1267);
  printint((long)triemax);
  print(1268L);
  printint((long)trieopptr);
  print(1269L);
  if (trieopptr != 1)
    printchar(115);
  print(1270L);
  printint((long)trieopsize);
  for (k = 255; k >= 0; k--) {   /*1326:*/
    if (trieused[k] > 0) {   /*:1324*/
      printnl(800);
      printint((long)trieused[k]);
      print(1271L);
      printint(k);
      GETFBUF(fmtfile.f, memoryword).int_ = k;
      PUT(fmtfile.f, memoryword);
      GETFBUF(fmtfile.f, memoryword).int_ = trieused[k];
      PUT(fmtfile.f, memoryword);
    }
  }
  GETFBUF(fmtfile.f, memoryword).int_ = interaction;
  PUT(fmtfile.f, memoryword);
  GETFBUF(fmtfile.f, memoryword).int_ = formatident;
  PUT(fmtfile.f, memoryword);
  GETFBUF(fmtfile.f, memoryword).int_ = 69069L;
  PUT(fmtfile.f, memoryword);
  eqtb[5293].int_ = 0;   /*:1326*/
  /*1329:*/
  /*:1329*/
  wclose(&fmtfile);
}


/*:1302*/
/*1348:*/
/*1349:*/
Static Void newwhatsit(s, w)
smallnumber s, w;
{
  halfword p;

  p = getnode((long)w);
  mem[p - memmin].hh.UU.U2.b0 = 8;
  mem[p - memmin].hh.UU.U2.b1 = s;
  mem[curlist.tailfield - memmin].hh.rh = p;
  curlist.tailfield = p;
}


/*:1349*/
/*1350:*/
Static Void newwritewhatsit(w)
smallnumber w;
{
  newwhatsit(curchr, w);
  if (w != 2)
    scanfourbitint();
  else {
    scanint();
    if (curval < 0)
      curval = 17;
    else if (curval > 15)
      curval = 16;
  }
  mem[curlist.tailfield - memmin + 1].hh.UU.lh = curval;
}


/*:1350*/
Static Void doextension()
{
  long k;
  halfword p;

  switch (curchr) {

  case 0:   /*1351:*/
    newwritewhatsit(3);
    scanoptionalequals();
    scanfilename();
    mem[curlist.tailfield - memmin + 1].hh.rh = curname;
    mem[curlist.tailfield - memmin + 2].hh.UU.lh = curarea;
    mem[curlist.tailfield - memmin + 2].hh.rh = curext;
    break;
    /*:1351*/

  case 1:   /*1352:*/
    k = curcs;
    newwritewhatsit(2);
    curcs = k;
    p = scantoks(false, false);
    mem[curlist.tailfield - memmin + 1].hh.rh = defref;
    break;
    /*:1352*/

  case 2:   /*1353:*/
    newwritewhatsit(2);
    mem[curlist.tailfield - memmin + 1].hh.rh = 0;
    break;
    /*:1353*/

  case 3:   /*1354:*/
    newwhatsit(3, 2);
    mem[curlist.tailfield - memmin + 1].hh.UU.lh = 0;
    p = scantoks(false, true);
    mem[curlist.tailfield - memmin + 1].hh.rh = defref;
    break;
    /*:1354*/

  case 4:   /*1375:*/
    getxtoken();
    if (curcmd == 59 && curchr <= 2) {
      p = curlist.tailfield;
      doextension();
      outwhat(curlist.tailfield);
      flushnodelist(curlist.tailfield);
      curlist.tailfield = p;
      mem[p - memmin].hh.rh = 0;
    } else
      backinput();
    break;
    /*:1375*/

  case 5:   /*1377:*/
    if (abs(curlist.modefield) != 102)
      reportillegalcase();
    else {
      newwhatsit(4, 2);
      scanint();
      if (curval <= 0)
	curlist.auxfield.hh.rh = 0;
      else if (curval > 255)
	curlist.auxfield.hh.rh = 0;
      else
	curlist.auxfield.hh.rh = curval;
      mem[curlist.tailfield - memmin + 1].hh.rh = curlist.auxfield.hh.rh;
      mem[curlist.tailfield - memmin + 1].hh.UU.U2.b0 = normmin(eqtb[5313].int_);
      mem[curlist.tailfield - memmin + 1].hh.UU.U2.b1 = normmin(eqtb[5314].int_);
    }
    break;

  /*:1377*/
  default:
    confusion(1291);
    break;
  }
}


/*:1348*/
/*1376:*/
Static Void fixlanguage()
{
  ASCIIcode l;

  if (eqtb[5312].int_ <= 0)
    l = 0;
  else if (eqtb[5312].int_ > 255)
    l = 0;
  else
    l = eqtb[5312].int_;
  if (l == curlist.auxfield.hh.rh)
    return;
  newwhatsit(4, 2);
  mem[curlist.tailfield - memmin + 1].hh.rh = l;
  curlist.auxfield.hh.rh = l;
  mem[curlist.tailfield - memmin + 1].hh.UU.U2.b0 = normmin(eqtb[5313].int_);
  mem[curlist.tailfield - memmin + 1].hh.UU.U2.b1 = normmin(eqtb[5314].int_);
}


/*:1376*/
/*1068:*/
Static Void handlerightbrace()
{
  halfword p, q;
  scaled d;
  long f;

  switch (curgroup) {

  case 1:
    unsave();
    break;

  case 0:
    printnl(262);
    print(1044L);
    helpptr = 2;
    helpline[1] = 1045;
    helpline[0] = 1046;
    error();
    break;

  case 14:
  case 15:
  case 16:   /*1085:*/
    extrarightbrace();
    break;

  case 2:
    package(0);
    break;

  case 3:
    adjusttail = 29995;
    package(0);
    break;

  case 4:
    endgraf();
    package(0);
    break;

  case 5:   /*:1085*/
    endgraf();
    package(4);
    break;
    /*1100:*/

  case 11:
    endgraf();
    q = eqtb[2891].hh.rh;
    mem[q - memmin].hh.rh++;
    d = eqtb[5835].int_;
    f = eqtb[5304].int_;
    unsave();
    saveptr--;
    p = vpackage(mem[curlist.headfield - memmin].hh.rh, 0L, 1, 1073741823L);
    popnest();
    if (savestack[saveptr].int_ < 255) {
      mem[curlist.tailfield - memmin].hh.rh = getnode(5L);
      curlist.tailfield = mem[curlist.tailfield - memmin].hh.rh;
      mem[curlist.tailfield - memmin].hh.UU.U2.b0 = 3;
      mem[curlist.tailfield - memmin].hh.UU.U2.b1 = savestack[saveptr].int_;
      mem[curlist.tailfield - memmin + 3].int_ =
	mem[p - memmin + 3].int_ + mem[p - memmin + 2].int_;
      mem[curlist.tailfield - memmin + 4].hh.UU.lh = mem[p - memmin + 5].hh.rh;
      mem[curlist.tailfield - memmin + 4].hh.rh = q;
      mem[curlist.tailfield - memmin + 2].int_ = d;
      mem[curlist.tailfield - memmin + 1].int_ = f;
    } else {
      mem[curlist.tailfield - memmin].hh.rh = getnode(2L);
      curlist.tailfield = mem[curlist.tailfield - memmin].hh.rh;
      mem[curlist.tailfield - memmin].hh.UU.U2.b0 = 5;
      mem[curlist.tailfield - memmin].hh.UU.U2.b1 = 0;
      mem[curlist.tailfield - memmin + 1].int_ = mem[p - memmin + 5].hh.rh;
      deleteglueref(q);
    }
    freenode(p, 7);
    if (nestptr == 0)
      buildpage();
    break;

  case 8:   /*1026:*/
    if (curinput.locfield != 0 ||
	curinput.indexfield != 6 && curinput.indexfield != 3)
    {   /*1027:*/
      printnl(262);
      print(1010L);
      helpptr = 2;
      helpline[1] = 1011;
      helpline[0] = 1012;
      error();
      do {
	gettoken();
      } while (curinput.locfield != 0);
    }
    /*:1027*/
    endtokenlist();
    endgraf();
    unsave();
    outputactive = false;
    insertpenalties = 0;
    /*1028:*/
    if (eqtb[3932].hh.rh != 0) {
      printnl(262);
      print(1013L);
      printesc(409);
      printint(255L);
      helpptr = 3;
      helpline[2] = 1014;
      helpline[1] = 1015;
      helpline[0] = 1016;
      boxerror(255);
    }  /*:1028*/
    if (curlist.tailfield != curlist.headfield) {
      mem[pagetail - memmin].hh.rh = mem[curlist.headfield - memmin].hh.rh;
      pagetail = curlist.tailfield;
    }
    if (mem[29998 - memmin].hh.rh != 0) {
      if (mem[29999 - memmin].hh.rh == 0)
	nest[0].tailfield = pagetail;
      mem[pagetail - memmin].hh.rh = mem[29999 - memmin].hh.rh;
      mem[29999 - memmin].hh.rh = mem[29998 - memmin].hh.rh;
      mem[29998 - memmin].hh.rh = 0;
      pagetail = 29998;
    }
    popnest();
    buildpage();
    break;
    /*:1026*/
    /*:1100*/
    /*1118:*/

  case 10:
    builddiscretionary();
    break;

  /*:1118*/
  /*1132:*/
  case 6:
    backinput();
    curtok = 6710;
    printnl(262);
    print(625L);
    printesc(899);
    print(626L);
    helpptr = 1;
    helpline[0] = 1125;
    inserror();
    break;

  /*:1132*/
  /*1133:*/
  case 7:
    endgraf();
    unsave();
    alignpeek();
    break;

  /*:1133*/
  /*1168:*/
  case 12:   /*:1168*/
    endgraf();
    unsave();
    saveptr -= 2;
    p = vpackage(mem[curlist.headfield - memmin].hh.rh,
		 savestack[saveptr+1].int_, (int)savestack[saveptr].int_,
		 1073741823L);
    popnest();
    mem[curlist.tailfield - memmin].hh.rh = newnoad();
    curlist.tailfield = mem[curlist.tailfield - memmin].hh.rh;
    mem[curlist.tailfield - memmin].hh.UU.U2.b0 = 29;
    mem[curlist.tailfield - memmin + 1].hh.rh = 2;
    mem[curlist.tailfield - memmin + 1].hh.UU.lh = p;
    break;
    /*1173:*/

  case 13:
    buildchoices();
    break;

  /*:1173*/
  /*1186:*/
  case 9:   /*:1186*/
    unsave();
    saveptr--;
    mem[savestack[saveptr].int_ - memmin].hh.rh = 3;
    p = finmlist(0);
    mem[savestack[saveptr].int_ - memmin].hh.UU.lh = p;
    if (p != 0) {
      if (mem[p - memmin].hh.rh == 0) {
	if (mem[p - memmin].hh.UU.U2.b0 == 16) {
	  if (mem[p - memmin + 3].hh.rh == 0) {
	    if (mem[p - memmin + 2].hh.rh == 0) {
	      mem[savestack[saveptr].int_ - memmin].hh = mem[p - memmin + 1].hh;
	      freenode(p, 4);
	    }
	  }
	} else if (mem[p - memmin].hh.UU.U2.b0 == 28) {
	  if (savestack[saveptr].int_ == curlist.tailfield + 1) {
	    if (mem[curlist.tailfield - memmin].hh.UU.U2.b0 == 16) {
		  /*1187:*/
		    q = curlist.headfield;
	      while (mem[q - memmin].hh.rh != curlist.tailfield)
		q = mem[q - memmin].hh.rh;
	      mem[q - memmin].hh.rh = p;
	      freenode(curlist.tailfield, 4);
	      curlist.tailfield = p;
	    }
	    /*:1187*/
	  }
	}
      }
    }
    break;

  default:
    confusion(1047);
    break;
  }
}


/*:1068*/
Static Void maincontrol()
{
  long t;

  if (eqtb[3418].hh.rh != 0)
    begintokenlist(eqtb[3418].hh.rh, 12);
_L60:
  getxtoken();
_L21:   /*1031:*/
  if (interrupt != 0) {
    if (OKtointerrupt) {
      backinput();
      if (interrupt != 0)
	pauseforinstructions();
      goto _L60;
    }
  }
  /*if panicking then checkmem(false);*/
  if (eqtb[5298].int_ > 0)   /*:1031*/
    showcurcmdchr();
  switch (abs(curlist.modefield) + curcmd) {

  case 113:
  case 114:
  case 170:
    goto _L70;
    break;

  case 118:
    scancharnum();
    curchr = curval;
    goto _L70;
    break;

  case 167:
    getxtoken();
    if (curcmd == 11 || curcmd == 12 || curcmd == 68 || curcmd == 16)
      cancelboundary = true;
    goto _L21;
    break;

  case 112:
    if (curlist.auxfield.hh.UU.lh == 1000)
      goto _L120;
    appspace();
    break;

  case 166:
  case 267:   /*1045:*/
    goto _L120;
    break;

  case 1:
  case 102:
  case 203:
  case 11:
  case 213:
  case 268:
    /* blank case */
    break;

  case 40:
  case 141:
  case 242:   /*406:*/
    do {
      getxtoken();   /*:406*/
    } while (curcmd == 10);
    goto _L21;
    break;

  case 15:
    if (itsallover())
      goto _L10;
    break;

  /*1048:*/
  case 23:
  case 123:
  case 224:
  case 71:
  case 172:
  case 273:
  case 39:
  case 45:
  case 49:
  case 150:
  case 7:
  case 108:
  case 209:
    /*:1048*/
    /*1098:*/
    /*:1098*/
    /*1111:*/
    /*:1111*/
    /*1144:*/
    /*:1144*/
    reportillegalcase();
    break;

  /*1046:*/
  case 8:
  case 109:
  case 9:
  case 110:
  case 18:
  case 119:
  case 70:
  case 171:
  case 51:
  case 152:
  case 16:
  case 117:
  case 50:
  case 151:
  case 53:
  case 154:
  case 67:
  case 168:
  case 54:
  case 155:
  case 55:
  case 156:
  case 57:
  case 158:
  case 56:
  case 157:
  case 31:
  case 132:
  case 52:
  case 153:
  case 29:
  case 130:
  case 47:
  case 148:
  case 212:
  case 216:
  case 217:
  case 230:
  case 227:
  case 236:
  case 239:   /*:1046*/
    insertdollarsign();
    break;

  /*1056:*/
  case 37:
  case 137:
  case 238:
    mem[curlist.tailfield - memmin].hh.rh = scanrulespec();
    curlist.tailfield = mem[curlist.tailfield - memmin].hh.rh;
    if (abs(curlist.modefield) == 1)
      curlist.auxfield.int_ = -65536000L;
    else if (abs(curlist.modefield) == 102)
      curlist.auxfield.hh.UU.lh = 1000;
    break;

  /*:1056*/
  /*1057:*/
  case 28:
  case 128:
  case 229:
  case 231:
    appendglue();
    break;

  case 30:
  case 131:
  case 232:
  case 233:
    appendkern();
    break;

  /*:1057*/
  /*1063:*/
  case 2:
  case 103:
    newsavelevel(1);
    break;

  case 62:
  case 163:
  case 264:
    newsavelevel(14);
    break;

  case 63:
  case 164:
  case 265:
    if (curgroup == 14)
      unsave();
    else
      offsave();
    break;

  /*:1063*/
  /*1067:*/
  case 3:
  case 104:
  case 205:
    handlerightbrace();
    break;

  /*:1067*/
  /*1073:*/
  case 22:
  case 124:
  case 225:
    t = curchr;
    scandimen(false, false, false);
    if (t == 0)
      scanbox(curval);
    else
      scanbox(-curval);
    break;

  case 32:
  case 133:
  case 234:
    scanbox(curchr + 1073742237L);
    break;

  case 21:
  case 122:
  case 223:
    beginbox(0L);
    break;

  /*:1073*/
  /*1090:*/
  case 44:
    newgraf(curchr > 0);
    break;

  case 12:
  case 13:
  case 17:
  case 69:
  case 4:
  case 24:
  case 36:
  case 46:
  case 48:
  case 27:
  case 34:
  case 65:
  case 66:
    backinput();
    newgraf(true);
    break;

  /*:1090*/
  /*1092:*/
  case 145:
  case 246:
    indentinhmode();
    break;

  /*:1092*/
  /*1094:*/
  case 14:
    normalparagraph();
    if (curlist.modefield > 0)
      buildpage();
    break;

  case 115:
    if (alignstate < 0)
      offsave();
    endgraf();
    if (curlist.modefield == 1)
      buildpage();
    break;

  case 116:
  case 129:
  case 138:
  case 126:
  case 134:
    headforvmode();
    break;

  /*:1094*/
  /*1097:*/
  case 38:
  case 139:
  case 240:
  case 140:
  case 241:
    begininsertoradjust();
    break;

  case 19:
  case 120:
  case 221:   /*:1097*/
    makemark();
    break;
    /*1102:*/

  case 43:
  case 144:
  case 245:
    appendpenalty();
    break;

  /*:1102*/
  /*1104:*/
  case 26:
  case 127:
  case 228:
    deletelast();
    break;

  /*:1104*/
  /*1109:*/
  case 25:
  case 125:
  case 226:
    unpackage();
    break;

  /*:1109*/
  /*1112:*/
  case 146:
    appenditaliccorrection();
    break;

  case 247:
    mem[curlist.tailfield - memmin].hh.rh = newkern(0L);
    curlist.tailfield = mem[curlist.tailfield - memmin].hh.rh;
    break;

  /*:1112*/
  /*1116:*/
  case 149:
  case 250:
    appenddiscretionary();
    break;

  /*:1116*/
  /*1122:*/
  case 147:
    makeaccent();
    break;

  /*:1122*/
  /*1126:*/
  case 6:
  case 107:
  case 208:
  case 5:
  case 106:
  case 207:
    alignerror();
    break;

  case 35:
  case 136:
  case 237:
    noalignerror();
    break;

  case 64:
  case 165:
  case 266:   /*:1126*/
    omiterror();
    break;
    /*1130:*/

  case 33:
  case 135:
    initalign();
    break;

  case 235:
    if (privileged()) {
      if (curgroup == 15)
	initalign();
      else
	offsave();
    }
    break;

  case 10:
  case 111:   /*:1130*/
    doendv();
    break;
    /*1134:*/

  case 68:
  case 169:
  case 270:
    cserror();
    break;

  /*:1134*/
  /*1137:*/
  case 105:
    initmath();
    break;

  /*:1137*/
  /*1140:*/
  case 251:
    if (privileged()) {
      if (curgroup == 15)
	starteqno();
      else
	offsave();
    }
    break;

  /*:1140*/
  /*1150:*/
  case 204:
    mem[curlist.tailfield - memmin].hh.rh = newnoad();
    curlist.tailfield = mem[curlist.tailfield - memmin].hh.rh;
    backinput();
    scanmath(curlist.tailfield + 1);
    break;

  /*:1150*/
  /*1154:*/
  case 214:
  case 215:
  case 271:
    setmathchar((long)eqtb[curchr+5006].hh.rh);
    break;

  case 219:
    scancharnum();
    curchr = curval;
    setmathchar((long)eqtb[curchr+5006].hh.rh);
    break;

  case 220:
    scanfifteenbitint();
    setmathchar(curval);
    break;

  case 272:
    setmathchar((long)curchr);
    break;

  case 218:
    scantwentysevenbitint();
    setmathchar(curval / 4096);
    break;

  /*:1154*/
  /*1158:*/
  case 253:
    mem[curlist.tailfield - memmin].hh.rh = newnoad();
    curlist.tailfield = mem[curlist.tailfield - memmin].hh.rh;
    mem[curlist.tailfield - memmin].hh.UU.U2.b0 = curchr;
    scanmath(curlist.tailfield + 1);
    break;

  case 254:   /*:1158*/
    mathlimitswitch();
    break;
    /*1162:*/

  case 269:
    mathradical();
    break;

  /*:1162*/
  /*1164:*/
  case 248:
  case 249:
    mathac();
    break;

  /*:1164*/
  /*1167:*/
  case 259:
    scanspec(12, false);
    normalparagraph();
    pushnest();
    curlist.modefield = -1;
    curlist.auxfield.int_ = -65536000L;
    if (eqtb[3417].hh.rh != 0)
      begintokenlist(eqtb[3417].hh.rh, 11);
    break;

  /*:1167*/
  /*1171:*/
  case 256:
    mem[curlist.tailfield - memmin].hh.rh = newstyle(curchr);
    curlist.tailfield = mem[curlist.tailfield - memmin].hh.rh;
    break;

  case 258:
    mem[curlist.tailfield - memmin].hh.rh = newglue(0);
    curlist.tailfield = mem[curlist.tailfield - memmin].hh.rh;
    mem[curlist.tailfield - memmin].hh.UU.U2.b1 = 98;
    break;

  case 257:
    appendchoices();
    break;

  /*:1171*/
  /*1175:*/
  case 211:
  case 210:
    subsup();
    break;

  /*:1175*/
  /*1180:*/
  case 255:
    mathfraction();
    break;

  /*:1180*/
  /*1190:*/
  case 252:
    mathleftright();
    break;

  /*:1190*/
  /*1193:*/
  case 206:
    if (curgroup == 15)
      aftermath();
    else
      offsave();
    break;

  /*:1193*/
  /*1210:*/
  case 72:
  case 173:
  case 274:
  case 73:
  case 174:
  case 275:
  case 74:
  case 175:
  case 276:
  case 75:
  case 176:
  case 277:
  case 76:
  case 177:
  case 278:
  case 77:
  case 178:
  case 279:
  case 78:
  case 179:
  case 280:
  case 79:
  case 180:
  case 281:
  case 80:
  case 181:
  case 282:
  case 81:
  case 182:
  case 283:
  case 82:
  case 183:
  case 284:
  case 83:
  case 184:
  case 285:
  case 84:
  case 185:
  case 286:
  case 85:
  case 186:
  case 287:
  case 86:
  case 187:
  case 288:
  case 87:
  case 188:
  case 289:
  case 88:
  case 189:
  case 290:
  case 89:
  case 190:
  case 291:
  case 90:
  case 191:
  case 292:
  case 91:
  case 192:
  case 293:
  case 92:
  case 193:
  case 294:
  case 93:
  case 194:
  case 295:
  case 94:
  case 195:
  case 296:
  case 95:
  case 196:
  case 297:
  case 96:
  case 197:
  case 298:
  case 97:
  case 198:
  case 299:
  case 98:
  case 199:
  case 300:
  case 99:
  case 200:
  case 301:
  case 100:
  case 201:
  case 302:
  case 101:
  case 202:
  case 303:   /*:1210*/
    prefixedcommand();
    break;
    /*1268:*/

  case 41:
  case 142:
  case 243:   /*:1268*/
    gettoken();
    aftertoken = curtok;
    break;
    /*1271:*/

  case 42:
  case 143:
  case 244:   /*:1271*/
    gettoken();
    saveforafter(curtok);
    break;
    /*1274:*/

  case 61:
  case 162:
  case 263:
    openorclosein();
    break;

  /*:1274*/
  /*1276:*/
  case 59:
  case 160:
  case 261:
    issuemessage();
    break;

  /*:1276*/
  /*1285:*/
  case 58:
  case 159:
  case 260:
    shiftcase();
    break;

  /*:1285*/
  /*1290:*/
  case 20:
  case 121:
  case 222:
    showwhatever();
    break;

  /*:1290*/
  /*1347:*/
  case 60:
  case 161:
  case 262:
    doextension();
    break;
    /*:1347*/
    /*:1045*/
  }
  goto _L60;
_L70:   /*1034:*/
  mains = eqtb[curchr+4750].hh.rh;
  if (mains == 1000)
    curlist.auxfield.hh.UU.lh = 1000;
  else if (mains < 1000) {
    if (mains > 0)
      curlist.auxfield.hh.UU.lh = mains;
  } else if (curlist.auxfield.hh.UU.lh < 1000)
    curlist.auxfield.hh.UU.lh = 1000;
  else
    curlist.auxfield.hh.UU.lh = mains;
  mainf = eqtb[3933].hh.rh;
  bchar = fontbchar[mainf];
  falsebchar = fontfalsebchar[mainf];
  if (curlist.modefield > 0) {
    if (eqtb[5312].int_ != curlist.auxfield.hh.rh)
      fixlanguage();
  }
  ligstack = avail;
  if (ligstack == 0)
    ligstack = getavail();
  else {   /*dynused:=dynused+1;*/
    avail = mem[ligstack - memmin].hh.rh;
    mem[ligstack - memmin].hh.rh = 0;
  }
  mem[ligstack - memmin].hh.UU.U2.b0 = mainf;
  curl = curchr;
  mem[ligstack - memmin].hh.UU.U2.b1 = curl;
  curq = curlist.tailfield;
  if (cancelboundary) {
    cancelboundary = false;
    maink = 0;
  } else
    maink = bcharlabel[mainf];
  if (maink == 0)
    goto _L92;
  curr = curl;
  curl = 256;
  goto _L111;
_L80:   /*1035:*/
  if (curl < 256) {
    if (mem[curq - memmin].hh.rh > 0) {
      if (mem[curlist.tailfield - memmin].hh.UU.U2.b1 == hyphenchar[mainf])
	insdisc = true;
    }
    if (ligaturepresent) {
      mainp = newligature(mainf, curl, mem[curq - memmin].hh.rh);
      if (lfthit) {
	mem[mainp - memmin].hh.UU.U2.b1 = 2;
	lfthit = false;
      }
      if (rthit) {
	if (ligstack == 0) {
	  mem[mainp - memmin].hh.UU.U2.b1++;
	  rthit = false;
	}
      }
      mem[curq - memmin].hh.rh = mainp;
      curlist.tailfield = mainp;
      ligaturepresent = false;
    }
    if (insdisc) {
      insdisc = false;
      if (curlist.modefield > 0) {
	mem[curlist.tailfield - memmin].hh.rh = newdisc();
	curlist.tailfield = mem[curlist.tailfield - memmin].hh.rh;
      }
    }
  }  /*:1035*/
_L90:   /*1036:*/
  if (ligstack == 0)
    goto _L21;
  curq = curlist.tailfield;
  curl = mem[ligstack - memmin].hh.UU.U2.b1;
_L91:
  if (ligstack < himemmin)
    goto _L95;
_L92:
  if (curchr < fontbc[mainf] || curchr > fontec[mainf]) {
    charwarning(mainf, curchr);
    mem[ligstack - memmin].hh.rh = avail;
    avail = ligstack;   /*dynused:=dynused-1;*/
    goto _L60;
  }
  maini = fontinfo[charbase[mainf] + curl].qqqq;
  if (maini.b0 <= 0) {
    charwarning(mainf, curchr);
    mem[ligstack - memmin].hh.rh = avail;
    avail = ligstack;   /*dynused:=dynused-1;*/
    goto _L60;
  }
  mem[curlist.tailfield - memmin].hh.rh = ligstack;
  curlist.tailfield = ligstack;   /*:1036*/
_L100:   /*1038:*/
  getnext();
  if (curcmd == 11)
    goto _L101;
  if (curcmd == 12)
    goto _L101;
  if (curcmd == 68)
    goto _L101;
  xtoken();
  if (curcmd == 11)
    goto _L101;
  if (curcmd == 12)
    goto _L101;
  if (curcmd == 68)
    goto _L101;
  if (curcmd == 16) {
    scancharnum();
    curchr = curval;
    goto _L101;
  }
  if (curcmd == 65)
    bchar = 256;
  curr = bchar;
  ligstack = 0;
  goto _L110;
_L101:
  mains = eqtb[curchr+4750].hh.rh;
  if (mains == 1000)
    curlist.auxfield.hh.UU.lh = 1000;
  else if (mains < 1000) {
    if (mains > 0)
      curlist.auxfield.hh.UU.lh = mains;
  } else if (curlist.auxfield.hh.UU.lh < 1000)
    curlist.auxfield.hh.UU.lh = 1000;
  else
    curlist.auxfield.hh.UU.lh = mains;
  ligstack = avail;
  if (ligstack == 0)
    ligstack = getavail();
  else {   /*dynused:=dynused+1;*/
    avail = mem[ligstack - memmin].hh.rh;
    mem[ligstack - memmin].hh.rh = 0;
  }
  mem[ligstack - memmin].hh.UU.U2.b0 = mainf;
  curr = curchr;
  mem[ligstack - memmin].hh.UU.U2.b1 = curr;
  if (curr == falsebchar)
    curr = 256;   /*:1038*/
_L110:   /*1039:*/
  if ((maini.b2 & 3) != 1)
    goto _L80;
  if (curr == 256)
    goto _L80;
  maink = ligkernbase[mainf] + maini.b3;
  mainj = fontinfo[maink].qqqq;
  if (mainj.b0 <= 128)
    goto _L112;
  maink = ligkernbase[mainf] + mainj.b2 * 256 + mainj.b3;
_L111:
  mainj = fontinfo[maink].qqqq;
_L112:
  if (mainj.b1 == curr) {
    if (mainj.b0 <= 128) {   /*1040:*/
      if (mainj.b2 >= 128) {
	if (curl < 256) {
	  if (mem[curq - memmin].hh.rh > 0) {
	    if (mem[curlist.tailfield - memmin].hh.UU.U2.b1 == hyphenchar[mainf])
	      insdisc = true;
	  }
	  if (ligaturepresent) {
	    mainp = newligature(mainf, curl, mem[curq - memmin].hh.rh);
	    if (lfthit) {
	      mem[mainp - memmin].hh.UU.U2.b1 = 2;
	      lfthit = false;
	    }
	    if (rthit) {
	      if (ligstack == 0) {
		mem[mainp - memmin].hh.UU.U2.b1++;
		rthit = false;
	      }
	    }
	    mem[curq - memmin].hh.rh = mainp;
	    curlist.tailfield = mainp;
	    ligaturepresent = false;
	  }
	  if (insdisc) {
	    insdisc = false;
	    if (curlist.modefield > 0) {
	      mem[curlist.tailfield - memmin].hh.rh = newdisc();
	      curlist.tailfield = mem[curlist.tailfield - memmin].hh.rh;
	    }
	  }
	}
	mem[curlist.tailfield - memmin].hh.rh = newkern(
	    fontinfo[kernbase[mainf] + mainj.b2 * 256 + mainj.b3].int_);
	curlist.tailfield = mem[curlist.tailfield - memmin].hh.rh;
	goto _L90;
      }
      if (curl == 256)
	lfthit = true;
      else if (ligstack == 0)
	rthit = true;
      if (interrupt != 0)
	pauseforinstructions();
      switch (mainj.b2) {

      case 1:
      case 5:
	curl = mainj.b3;
	maini = fontinfo[charbase[mainf] + curl].qqqq;
	ligaturepresent = true;
	break;

      case 2:
      case 6:
	curr = mainj.b3;
	if (ligstack == 0) {
	  ligstack = newligitem(curr);
	  bchar = 256;
	} else if (ligstack >= himemmin) {
	  mainp = ligstack;
	  ligstack = newligitem(curr);
	  mem[ligstack - memmin + 1].hh.rh = mainp;
	} else
	  mem[ligstack - memmin].hh.UU.U2.b1 = curr;
	break;

      case 3:
	curr = mainj.b3;
	mainp = ligstack;
	ligstack = newligitem(curr);
	mem[ligstack - memmin].hh.rh = mainp;
	break;

      case 7:
      case 11:
	if (curl < 256) {
	  if (mem[curq - memmin].hh.rh > 0) {
	    if (mem[curlist.tailfield - memmin].hh.UU.U2.b1 == hyphenchar[mainf])
	      insdisc = true;
	  }
	  if (ligaturepresent) {
	    mainp = newligature(mainf, curl, mem[curq - memmin].hh.rh);
	    if (lfthit) {
	      mem[mainp - memmin].hh.UU.U2.b1 = 2;
	      lfthit = false;
	    }
	    if (false) {
	      if (ligstack == 0) {
		mem[mainp - memmin].hh.UU.U2.b1++;
		rthit = false;
	      }
	    }
	    mem[curq - memmin].hh.rh = mainp;
	    curlist.tailfield = mainp;
	    ligaturepresent = false;
	  }
	  if (insdisc) {
	    insdisc = false;
	    if (curlist.modefield > 0) {
	      mem[curlist.tailfield - memmin].hh.rh = newdisc();
	      curlist.tailfield = mem[curlist.tailfield - memmin].hh.rh;
	    }
	  }
	}
	curq = curlist.tailfield;
	curl = mainj.b3;
	maini = fontinfo[charbase[mainf] + curl].qqqq;
	ligaturepresent = true;
	break;

      default:
	curl = mainj.b3;
	ligaturepresent = true;
	if (ligstack == 0)
	  goto _L80;
	else
	  goto _L91;
	break;
      }
      if (mainj.b2 > 4) {
	if (mainj.b2 != 7)
	  goto _L80;
      }
      if (curl < 256)
	goto _L110;
      maink = bcharlabel[mainf];
      goto _L111;
    }  /*:1040*/
  }
  if (mainj.b0 == 0)
    maink++;
  else {
    if (mainj.b0 >= 128)
      goto _L80;
    maink += mainj.b0 + 1;
  }
  goto _L111;   /*:1039*/
_L95:   /*1037:*/
  mainp = mem[ligstack - memmin + 1].hh.rh;
  if (mainp > 0) {
    mem[curlist.tailfield - memmin].hh.rh = mainp;
    curlist.tailfield = mem[curlist.tailfield - memmin].hh.rh;
  }
  tempptr = ligstack;
  ligstack = mem[tempptr - memmin].hh.rh;
  freenode(tempptr, 2);
  maini = fontinfo[charbase[mainf] + curl].qqqq;
  ligaturepresent = true;
  if (ligstack == 0) {
    if (mainp > 0)
      goto _L100;
    curr = bchar;
  } else
    curr = mem[ligstack - memmin].hh.UU.U2.b1;
  goto _L110;   /*:1037*/
  /*:1034*/
_L120:   /*1041:*/
  if (eqtb[2893].hh.rh == 0) {   /*1042:*/
    mainp = fontglue[eqtb[3933].hh.rh];
    if (mainp == 0) {   /*:1042*/
      mainp = newspec(0);
      maink = parambase[eqtb[3933].hh.rh] + 2;
      mem[mainp - memmin + 1].int_ = fontinfo[maink].int_;
      mem[mainp - memmin + 2].int_ = fontinfo[maink+1].int_;
      mem[mainp - memmin + 3].int_ = fontinfo[maink+2].int_;
      fontglue[eqtb[3933].hh.rh] = mainp;
    }
    tempptr = newglue(mainp);
  } else
    tempptr = newparamglue(12);
  mem[curlist.tailfield - memmin].hh.rh = tempptr;
  curlist.tailfield = tempptr;
  goto _L60;   /*:1041*/
_L10: ;
}


/*:1030*/
/*1284:*/
Static Void giveerrhelp()
{
  tokenshow(eqtb[3420].hh.rh);
}


/*:1284*/
/*1303:*/
/*524:*/
Static boolean openfmtfile()
{
  boolean Result;
  short j;

  j = curinput.locfield;
  if (buffer[curinput.locfield] == 38) {
    curinput.locfield++;
    j = curinput.locfield;
    buffer[last] = 32;
    while (buffer[j] != 32)
      j++;
    packbufferedname(0, (long)curinput.locfield, j - 1L);
    if (wopenin(&fmtfile))
      goto _L40;
    packbufferedname(11, (long)curinput.locfield, j - 1L);
    if (wopenin(&fmtfile))
      goto _L40;
    fprintf(termout.f, "Sorry, I can't find that format; will try PLAIN.\n");
    fflush(termout.f);
    P_ioresult = 0;
  }
  packbufferedname(16, 1L, 0L);
  if (!wopenin(&fmtfile)) {
    fprintf(termout.f, "I can't find the PLAIN format file!\n");
    Result = false;
    goto _L10;
  }
_L40:
  curinput.locfield = j;
  Result = true;
_L10:
  return Result;
}


/*:524*/
Static boolean loadfmtfile()
{   /*1308:*/
  boolean Result = true;
  long j, k;
  halfword p = 0;
  halfword q;
  long x;
  fourquarters w;
  long FORLIM;

  x = GETFBUF(fmtfile.f, memoryword).int_;
  if (x != 504454778L)
    goto _L6666;
  GET(fmtfile.f, memoryword);
  x = GETFBUF(fmtfile.f, memoryword).int_;
  if (x != 0)
    goto _L6666;
  GET(fmtfile.f, memoryword);
  x = GETFBUF(fmtfile.f, memoryword).int_;
  if (x != 30000)
    goto _L6666;
  GET(fmtfile.f, memoryword);
  x = GETFBUF(fmtfile.f, memoryword).int_;
  if (x != 6106)
    goto _L6666;
  GET(fmtfile.f, memoryword);
  x = GETFBUF(fmtfile.f, memoryword).int_;
  if (x != 1777)
    goto _L6666;
  GET(fmtfile.f, memoryword);
  x = GETFBUF(fmtfile.f, memoryword).int_;
  if (x != 307)
    goto _L6666;   /*:1308*/
  /*1310:*/
  GET(fmtfile.f, memoryword);
  x = GETFBUF(fmtfile.f, memoryword).int_;
  if (x < 0)
    goto _L6666;
  if (x > poolsize) {
    fprintf(termout.f, "---! Must increase the string pool size\n");
    goto _L6666;
  }
  poolptr = x;
  GET(fmtfile.f, memoryword);
  x = GETFBUF(fmtfile.f, memoryword).int_;
  if (x < 0)
    goto _L6666;
  if (x > maxstrings) {
    fprintf(termout.f, "---! Must increase the max strings\n");
    goto _L6666;
  }
  strptr = x;
  FORLIM = strptr;
  for (k = 0; k <= FORLIM; k++) {
    GET(fmtfile.f, memoryword);
    x = GETFBUF(fmtfile.f, memoryword).int_;
    if ((unsigned long)x > poolptr)
      goto _L6666;
    strstart[k] = x;
  }
  k = 0;
  while (k + 4 < poolptr) {
    GET(fmtfile.f, memoryword);
    w = GETFBUF(fmtfile.f, memoryword).qqqq;
    strpool[k] = w.b0;
    strpool[k+1] = w.b1;
    strpool[k+2] = w.b2;
    strpool[k+3] = w.b3;
    k += 4;
  }
  k = poolptr - 4;
  GET(fmtfile.f, memoryword);
  w = GETFBUF(fmtfile.f, memoryword).qqqq;
  strpool[k] = w.b0;
  strpool[k+1] = w.b1;
  strpool[k+2] = w.b2;
  strpool[k+3] = w.b3;
  initstrptr = strptr;
  initpoolptr = poolptr;   /*:1310*/
  /*1312:*/
  GET(fmtfile.f, memoryword);
  x = GETFBUF(fmtfile.f, memoryword).int_;
  if (x < 1019 || x > 29986)
    goto _L6666;
  lomemmax = x;
  GET(fmtfile.f, memoryword);
  x = GETFBUF(fmtfile.f, memoryword).int_;
  if (x < 20 || x > lomemmax)
    goto _L6666;
  rover = x;
  q = rover;
  do {
    for (k = p; k <= q + 1; k++) {
      GET(fmtfile.f, memoryword);
      mem[k - memmin] = GETFBUF(fmtfile.f, memoryword);
    }
    p = q + mem[q - memmin].hh.UU.lh;
    if (p > lomemmax ||
	q >= mem[q - memmin + 1].hh.rh && mem[q - memmin + 1].hh.rh != rover)
      goto _L6666;
    q = mem[q - memmin + 1].hh.rh;
  } while (q != rover);
  FORLIM = lomemmax;
  for (k = p; k <= FORLIM; k++) {
    GET(fmtfile.f, memoryword);
    mem[k - memmin] = GETFBUF(fmtfile.f, memoryword);
  }
  if (memmin < -2) {
    p = mem[rover - memmin + 1].hh.UU.lh;
    q = memmin + 1;
    mem[0].hh.rh = 0;
    mem[0].hh.UU.lh = 0;
    mem[p - memmin + 1].hh.rh = q;
    mem[rover - memmin + 1].hh.UU.lh = q;
    mem[q - memmin + 1].hh.rh = rover;
    mem[q - memmin + 1].hh.UU.lh = p;
    mem[q - memmin].hh.rh = 65535L;
    mem[q - memmin].hh.UU.lh = -q;
  }
  GET(fmtfile.f, memoryword);
  x = GETFBUF(fmtfile.f, memoryword).int_;
  if (x <= lomemmax || x > 29987)
    goto _L6666;
  himemmin = x;
  GET(fmtfile.f, memoryword);
  x = GETFBUF(fmtfile.f, memoryword).int_;
  if ((unsigned long)x > 30000)
    goto _L6666;
  avail = x;
  memend = 30000;
  FORLIM = memend;
  for (k = himemmin; k <= FORLIM; k++) {
    GET(fmtfile.f, memoryword);
    mem[k - memmin] = GETFBUF(fmtfile.f, memoryword);
  }
  GET(fmtfile.f, memoryword);
  varused = GETFBUF(fmtfile.f, memoryword).int_;
  GET(fmtfile.f, memoryword);
  dynused = GETFBUF(fmtfile.f, memoryword).int_;   /*:1312*/
  /*1314:*/
  /*1317:*/
  k = 1;
  do {
    GET(fmtfile.f, memoryword);
    x = GETFBUF(fmtfile.f, memoryword).int_;
    if (x < 1 || k + x > 6107)
      goto _L6666;
    for (j = k - 1; j <= k + x - 2; j++) {
      GET(fmtfile.f, memoryword);
      eqtb[j] = GETFBUF(fmtfile.f, memoryword);
    }
    k += x;
    GET(fmtfile.f, memoryword);
    x = GETFBUF(fmtfile.f, memoryword).int_;
    if (x < 0 || k + x > 6107)
      goto _L6666;
    for (j = k - 1; j <= k + x - 2; j++)
      eqtb[j] = eqtb[k-2];
    k += x;   /*:1317*/
  } while (k <= 6106);
  GET(fmtfile.f, memoryword);
  x = GETFBUF(fmtfile.f, memoryword).int_;
  if (x < 514 || x > 2614)
    goto _L6666;
  parloc = x;
  partoken = parloc + 4095;
  GET(fmtfile.f, memoryword);
  x = GETFBUF(fmtfile.f, memoryword).int_;
  if (x < 514 || x > 2614)
    goto _L6666;
  writeloc = x;
  /*1319:*/
  GET(fmtfile.f, memoryword);
  x = GETFBUF(fmtfile.f, memoryword).int_;
  if (x < 514 || x > 2614)
    goto _L6666;
  hashused = x;
  p = 513;
  do {
    GET(fmtfile.f, memoryword);
    x = GETFBUF(fmtfile.f, memoryword).int_;
    if (x <= p || x > hashused)
      goto _L6666;
    p = x;
    GET(fmtfile.f, memoryword);
    hash[p-514] = GETFBUF(fmtfile.f, memoryword).hh;
  } while (p != hashused);
  for (p = hashused - 513; p <= 2366; p++) {
    GET(fmtfile.f, memoryword);
    hash[p] = GETFBUF(fmtfile.f, memoryword).hh;
  }
  GET(fmtfile.f, memoryword);
  cscount = GETFBUF(fmtfile.f, memoryword).int_;   /*:1319*/
  /*:1314*/
  /*1321:*/
  GET(fmtfile.f, memoryword);
  x = GETFBUF(fmtfile.f, memoryword).int_;
  if (x < 7)
    goto _L6666;
  if (x > fontmemsize) {
    fprintf(termout.f, "---! Must increase the font mem size\n");
    goto _L6666;
  }
  fmemptr = x;
  FORLIM = fmemptr;
  for (k = 0; k < FORLIM; k++) {
    GET(fmtfile.f, memoryword);
    fontinfo[k] = GETFBUF(fmtfile.f, memoryword);
  }
  GET(fmtfile.f, memoryword);
  x = GETFBUF(fmtfile.f, memoryword).int_;
  if (x < 0)
    goto _L6666;
  if (x > fontmax) {
    fprintf(termout.f, "---! Must increase the font max\n");
    goto _L6666;
  }
  fontptr = x;
  FORLIM = fontptr;
  for (k = 0; k <= FORLIM; k++) {   /*1323:*/
    GET(fmtfile.f, memoryword);
    fontcheck[k] = GETFBUF(fmtfile.f, memoryword).qqqq;
    GET(fmtfile.f, memoryword);
    fontsize[k] = GETFBUF(fmtfile.f, memoryword).int_;
    GET(fmtfile.f, memoryword);
    fontdsize[k] = GETFBUF(fmtfile.f, memoryword).int_;
    GET(fmtfile.f, memoryword);
    x = GETFBUF(fmtfile.f, memoryword).int_;
    if ((unsigned long)x > 65535L)
      goto _L6666;
    fontparams[k] = x;
    GET(fmtfile.f, memoryword);
    hyphenchar[k] = GETFBUF(fmtfile.f, memoryword).int_;
    GET(fmtfile.f, memoryword);
    skewchar[k] = GETFBUF(fmtfile.f, memoryword).int_;
    GET(fmtfile.f, memoryword);
    x = GETFBUF(fmtfile.f, memoryword).int_;
    if ((unsigned long)x > strptr)
      goto _L6666;
    fontname[k] = x;
    GET(fmtfile.f, memoryword);
    x = GETFBUF(fmtfile.f, memoryword).int_;
    if ((unsigned long)x > strptr)
      goto _L6666;
    fontarea[k] = x;
    GET(fmtfile.f, memoryword);
    x = GETFBUF(fmtfile.f, memoryword).int_;
    if ((unsigned long)x > 255)
      goto _L6666;
    fontbc[k] = x;
    GET(fmtfile.f, memoryword);
    x = GETFBUF(fmtfile.f, memoryword).int_;
    if ((unsigned long)x > 255)
      goto _L6666;
    fontec[k] = x;
    GET(fmtfile.f, memoryword);
    charbase[k] = GETFBUF(fmtfile.f, memoryword).int_;
    GET(fmtfile.f, memoryword);
    widthbase[k] = GETFBUF(fmtfile.f, memoryword).int_;
    GET(fmtfile.f, memoryword);
    heightbase[k] = GETFBUF(fmtfile.f, memoryword).int_;
    GET(fmtfile.f, memoryword);
    depthbase[k] = GETFBUF(fmtfile.f, memoryword).int_;
    GET(fmtfile.f, memoryword);
    italicbase[k] = GETFBUF(fmtfile.f, memoryword).int_;
    GET(fmtfile.f, memoryword);
    ligkernbase[k] = GETFBUF(fmtfile.f, memoryword).int_;
    GET(fmtfile.f, memoryword);
    kernbase[k] = GETFBUF(fmtfile.f, memoryword).int_;
    GET(fmtfile.f, memoryword);
    extenbase[k] = GETFBUF(fmtfile.f, memoryword).int_;
    GET(fmtfile.f, memoryword);
    parambase[k] = GETFBUF(fmtfile.f, memoryword).int_;
    GET(fmtfile.f, memoryword);
    x = GETFBUF(fmtfile.f, memoryword).int_;
    if ((unsigned long)x > lomemmax)
      goto _L6666;
    fontglue[k] = x;
    GET(fmtfile.f, memoryword);
    x = GETFBUF(fmtfile.f, memoryword).int_;
    if ((unsigned long)x >= fmemptr)
      goto _L6666;
    bcharlabel[k] = x;
    GET(fmtfile.f, memoryword);
    x = GETFBUF(fmtfile.f, memoryword).int_;
    if ((unsigned long)x > 256)
      goto _L6666;
    fontbchar[k] = x;
    GET(fmtfile.f, memoryword);
    x = GETFBUF(fmtfile.f, memoryword).int_;
    if ((unsigned long)x > 256)
      goto _L6666;
    fontfalsebchar[k] = x;
  }
  /*:1323*/
  /*:1321*/
  /*1325:*/
  GET(fmtfile.f, memoryword);
  x = GETFBUF(fmtfile.f, memoryword).int_;
  if ((unsigned long)x > 307)
    goto _L6666;
  hyphcount = x;
  FORLIM = hyphcount;
  for (k = 1; k <= FORLIM; k++) {
    GET(fmtfile.f, memoryword);
    x = GETFBUF(fmtfile.f, memoryword).int_;
    if ((unsigned long)x > 307)
      goto _L6666;
    j = x;
    GET(fmtfile.f, memoryword);
    x = GETFBUF(fmtfile.f, memoryword).int_;
    if ((unsigned long)x > strptr)
      goto _L6666;
    hyphword[j] = x;
    GET(fmtfile.f, memoryword);
    x = GETFBUF(fmtfile.f, memoryword).int_;
    if ((unsigned long)x > 65535L)
      goto _L6666;
    hyphlist[j] = x;
  }
  GET(fmtfile.f, memoryword);
  x = GETFBUF(fmtfile.f, memoryword).int_;
  if (x < 0)
    goto _L6666;
  if (x > triesize) {
    fprintf(termout.f, "---! Must increase the trie size\n");
    goto _L6666;
  }
  j = x;
  triemax = j;
  for (k = 0; k <= j; k++) {
    GET(fmtfile.f, memoryword);
    trie[k] = GETFBUF(fmtfile.f, memoryword).hh;
  }
  GET(fmtfile.f, memoryword);
  x = GETFBUF(fmtfile.f, memoryword).int_;
  if (x < 0)
    goto _L6666;
  if (x > trieopsize) {
    fprintf(termout.f, "---! Must increase the trie op size\n");
    goto _L6666;
  }
  j = x;
  trieopptr = j;
  for (k = 1; k <= j; k++) {
    GET(fmtfile.f, memoryword);
    x = GETFBUF(fmtfile.f, memoryword).int_;
    if ((unsigned long)x > 63)
      goto _L6666;
    hyfdistance[k-1] = x;
    GET(fmtfile.f, memoryword);
    x = GETFBUF(fmtfile.f, memoryword).int_;
    if ((unsigned long)x > 63)
      goto _L6666;
    hyfnum[k-1] = x;
    GET(fmtfile.f, memoryword);
    x = GETFBUF(fmtfile.f, memoryword).int_;
    if ((unsigned long)x > 255)
      goto _L6666;
    hyfnext[k-1] = x;
  }
  for (k = 0; k <= 255; k++)
    trieused[k] = 0;
  k = 256;
  while (j > 0) {
    GET(fmtfile.f, memoryword);
    x = GETFBUF(fmtfile.f, memoryword).int_;
    if ((unsigned long)x >= k)
      goto _L6666;
    k = x;
    GET(fmtfile.f, memoryword);
    x = GETFBUF(fmtfile.f, memoryword).int_;
    if (x < 1 || x > j)
      goto _L6666;
    trieused[k] = x;
    j -= x;
    opstart[k] = j;
  }
  trienotready = false;   /*:1325*/
  /*1327:*/
  GET(fmtfile.f, memoryword);
  x = GETFBUF(fmtfile.f, memoryword).int_;
  if ((unsigned long)x > 3)
    goto _L6666;
  interaction = x;
  GET(fmtfile.f, memoryword);
  x = GETFBUF(fmtfile.f, memoryword).int_;
  if ((unsigned long)x > strptr)
    goto _L6666;
  formatident = x;
  GET(fmtfile.f, memoryword);
  x = GETFBUF(fmtfile.f, memoryword).int_;
  if ((x != 69069L) | BUFEOF(fmtfile.f))
    goto _L6666;   /*:1327*/
  goto _L10;
_L6666:
  fprintf(termout.f, "(Fatal format file error; I'm stymied)\n");
  Result = false;
_L10:
  return Result;
}


/*:1303*/
/*1330:*/
/*1333:*/
Static Void closefilesandterminate()
{   /*1378:*/
  long k;

  for (k = 0; k <= 15; k++) {
    if (writeopen[k]) {
      /*:1378*/
      aclose(&writefile[k]);
    }
  }
  eqtb[5311].int_ = -1;
  /*if eqtb[5294].int>0 then[1334:]if logopened then begin writeln(logfile,
' ');writeln(logfile,'Here is how much of TeX''s memory',' you used:');
write(logfile,' ',strptr-initstrptr:1,' string');
if strptr<>initstrptr+1 then write(logfile,'s');
writeln(logfile,' out of ',maxstrings-initstrptr:1);
writeln(logfile,' ',poolptr-initpoolptr:1,' string characters out of ',
poolsize-initpoolptr:1);
writeln(logfile,' ',lomemmax-memmin+memend-himemmin+2:1,
' words of memory out of ',memend+1-memmin:1);
writeln(logfile,' ',cscount:1,' multiletter control sequences out of ',
2100:1);
write(logfile,' ',fmemptr:1,' words of font info for ',fontptr-0:1,
' font');if fontptr<>1 then write(logfile,'s');
writeln(logfile,', out of ',fontmemsize:1,' for ',fontmax-0:1);
write(logfile,' ',hyphcount:1,' hyphenation exception');
if hyphcount<>1 then write(logfile,'s');
writeln(logfile,' out of ',307:1);
writeln(logfile,' ',maxinstack:1,'i,',maxneststack:1,'n,',maxparamstack:
1,'p,',maxbufstack+1:1,'b,',maxsavestack+6:1,'s stack positions out of '
,stacksize:1,'i,',nestsize:1,'n,',paramsize:1,'p,',bufsize:1,'b,',
savesize:1,'s');end[:1334];*/
  /*642:*/
  while (curs > -1) {
    if (curs > 0) {
      dvibuf[dviptr] = 142;
      dviptr++;
      if (dviptr == dvilimit)
	dviswap();
    } else {
      dvibuf[dviptr] = 140;
      dviptr++;
      if (dviptr == dvilimit)
	dviswap();
      totalpages++;
    }
    curs--;
  }
  if (totalpages == 0)
    printnl(837);
  else {
    dvibuf[dviptr] = 248;
    dviptr++;
    if (dviptr == dvilimit)
      dviswap();
    dvifour(lastbop);
    lastbop = dvioffset + dviptr - 5;
    dvifour(25400000L);
    dvifour(473628672L);
    preparemag();
    dvifour(eqtb[5279].int_);
    dvifour(maxv);
    dvifour(maxh);
    dvibuf[dviptr] = maxpush / 256;
    dviptr++;
    if (dviptr == dvilimit)
      dviswap();
    dvibuf[dviptr] = maxpush & 255;
    dviptr++;
    if (dviptr == dvilimit)
      dviswap();
    dvibuf[dviptr] = (totalpages / 256) & 255;
    dviptr++;
    if (dviptr == dvilimit)
      dviswap();
    dvibuf[dviptr] = totalpages & 255;
    dviptr++;
    if (dviptr == dvilimit)
      dviswap();
    /*643:*/
    while (fontptr > 0) {   /*:643*/
      if (fontused[fontptr])
	dvifontdef(fontptr);
      fontptr--;
    }
    dvibuf[dviptr] = 249;
    dviptr++;
    if (dviptr == dvilimit)
      dviswap();
    dvifour(lastbop);
    dvibuf[dviptr] = 2;
    dviptr++;
    if (dviptr == dvilimit)
      dviswap();
    k = ((dvibufsize - dviptr) & 3) + 4;
    while (k > 0) {
      dvibuf[dviptr] = 223;
      dviptr++;
      if (dviptr == dvilimit)
	dviswap();
      k--;
    }
    /*599:*/
    if (dvilimit == halfbuf)
      writedvi(halfbuf, (int)(dvibufsize - 1));
    if (dviptr > 0)   /*:599*/
      writedvi(0, dviptr - 1);
    printnl(838);
    slowprint((long)outputfilename);
    print(286L);
    printint(totalpages);
    print(839L);
    if (totalpages != 1)
      printchar(115);
    print(840L);
    printint(dvioffset + dviptr);
    print(841L);
    bclose(&dvifile);
  }
  /*:642*/
  if (!logopened)
    return;
  putc('\n', logfile.f);
  aclose(&logfile);
  selector -= 2;
  if (selector != 17)
    return;
  printnl(1275);
  slowprint((long)logname);
  printchar(46);
}


/*:1333*/
/*1335:*/
Static Void finalcleanup()
{
  smallnumber c;

  c = curchr;
  if (c != 1)
    eqtb[5311].int_ = -1;
  if (jobname == 0)
    openlogfile();
  while (inputptr > 0) {
    if (curinput.statefield == 0)
      endtokenlist();
    else
      endfilereading();
  }
  while (openparens > 0) {
    print(1276L);
    openparens--;
  }
  if (curlevel > 1) {
    printnl(40);
    printesc(1277);
    print(1278L);
    printint(curlevel - 1L);
    printchar(41);
  }
  while (condptr != 0) {
    printnl(40);
    printesc(1277);
    print(1279L);
    printcmdchr(105, curif);
    if (ifline != 0) {
      print(1280L);
      printint(ifline);
    }
    print(1281L);
    ifline = mem[condptr - memmin + 1].int_;
    curif = mem[condptr - memmin].hh.UU.U2.b1;
    tempptr = condptr;
    condptr = mem[condptr - memmin].hh.rh;
    freenode(tempptr, 2);
  }
  if (history != 0) {
    if (history == 1 || interaction < 3) {
      if (selector == 19) {
	selector = 17;
	printnl(1282);
	selector = 19;
      }
    }
  }
  if (c == 1) {
    for (c = 0; c <= 4; c++) {
      if (curmark[c] != 0)
	deletetokenref(curmark[c]);
    }
    if (lastglue != 65535L)
      deleteglueref(lastglue);
    storefmtfile();
    goto _L10;
/* p2c: tex.p: Note: Deleting unreachable code [255] */
  }
_L10: ;
}


/*:1335*/
/*1336:*/
Static Void initprim()
{
  nonewcontrolsequence = false;
  /*226:*/
  primitive(376, 75, 2882);
  primitive(377, 75, 2883);
  primitive(378, 75, 2884);
  primitive(379, 75, 2885);
  primitive(380, 75, 2886);
  primitive(381, 75, 2887);
  primitive(382, 75, 2888);
  primitive(383, 75, 2889);
  primitive(384, 75, 2890);
  primitive(385, 75, 2891);
  primitive(386, 75, 2892);
  primitive(387, 75, 2893);
  primitive(388, 75, 2894);
  primitive(389, 75, 2895);
  primitive(390, 75, 2896);
  primitive(391, 76, 2897);
  primitive(392, 76, 2898);
  primitive(393, 76, 2899);   /*:226*/
  /*230:*/
  primitive(398, 72, 3413);
  primitive(399, 72, 3414);
  primitive(400, 72, 3415);
  primitive(401, 72, 3416);
  primitive(402, 72, 3417);
  primitive(403, 72, 3418);
  primitive(404, 72, 3419);
  primitive(405, 72, 3420);
  primitive(406, 72, 3421);
  /*:230*/
  /*238:*/
  primitive(420, 73, 5263);
  primitive(421, 73, 5264);
  primitive(422, 73, 5265);
  primitive(423, 73, 5266);
  primitive(424, 73, 5267);
  primitive(425, 73, 5268);
  primitive(426, 73, 5269);
  primitive(427, 73, 5270);
  primitive(428, 73, 5271);
  primitive(429, 73, 5272);
  primitive(430, 73, 5273);
  primitive(431, 73, 5274);
  primitive(432, 73, 5275);
  primitive(433, 73, 5276);
  primitive(434, 73, 5277);
  primitive(435, 73, 5278);
  primitive(436, 73, 5279);
  primitive(437, 73, 5280);
  primitive(438, 73, 5281);
  primitive(439, 73, 5282);
  primitive(440, 73, 5283);
  primitive(441, 73, 5284);
  primitive(442, 73, 5285);
  primitive(443, 73, 5286);
  primitive(444, 73, 5287);
  primitive(445, 73, 5288);
  primitive(446, 73, 5289);
  primitive(447, 73, 5290);
  primitive(448, 73, 5291);
  primitive(449, 73, 5292);
  primitive(450, 73, 5293);
  primitive(451, 73, 5294);
  primitive(452, 73, 5295);
  primitive(453, 73, 5296);
  primitive(454, 73, 5297);
  primitive(455, 73, 5298);
  primitive(456, 73, 5299);
  primitive(457, 73, 5300);
  primitive(458, 73, 5301);
  primitive(459, 73, 5302);
  primitive(460, 73, 5303);
  primitive(461, 73, 5304);
  primitive(462, 73, 5305);
  primitive(463, 73, 5306);
  primitive(464, 73, 5307);
  primitive(465, 73, 5308);
  primitive(466, 73, 5309);
  primitive(467, 73, 5310);
  primitive(468, 73, 5311);
  primitive(469, 73, 5312);
  primitive(470, 73, 5313);
  primitive(471, 73, 5314);
  primitive(472, 73, 5315);
  primitive(473, 73, 5316);
  primitive(474, 73, 5317);
  /*:238*/
  /*248:*/
  primitive(478, 74, 5830);
  primitive(479, 74, 5831);
  primitive(480, 74, 5832);
  primitive(481, 74, 5833);
  primitive(482, 74, 5834);
  primitive(483, 74, 5835);
  primitive(484, 74, 5836);
  primitive(485, 74, 5837);
  primitive(486, 74, 5838);
  primitive(487, 74, 5839);
  primitive(488, 74, 5840);
  primitive(489, 74, 5841);
  primitive(490, 74, 5842);
  primitive(491, 74, 5843);
  primitive(492, 74, 5844);
  primitive(493, 74, 5845);
  primitive(494, 74, 5846);
  primitive(495, 74, 5847);
  primitive(496, 74, 5848);
  primitive(497, 74, 5849);
  primitive(498, 74, 5850);   /*:248*/
  /*265:*/
  primitive(32, 64, 0);
  primitive(47, 44, 0);
  primitive(508, 45, 0);
  primitive(509, 90, 0);
  primitive(510, 40, 0);
  primitive(511, 41, 0);
  primitive(512, 61, 0);
  primitive(513, 16, 0);
  primitive(504, 107, 0);
  primitive(514, 15, 0);
  primitive(515, 92, 0);
  primitive(505, 67, 0);
  primitive(516, 62, 0);
  hash[2102].rh = 516;
  eqtb[2615] = eqtb[curval-1];
  primitive(517, 102, 0);
  primitive(518, 88, 0);
  primitive(519, 77, 0);
  primitive(520, 32, 0);
  primitive(521, 36, 0);
  primitive(522, 39, 0);
  primitive(330, 37, 0);
  primitive(351, 18, 0);
  primitive(523, 46, 0);
  primitive(524, 17, 0);
  primitive(525, 54, 0);
  primitive(526, 91, 0);
  primitive(527, 34, 0);
  primitive(528, 65, 0);
  primitive(529, 103, 0);
  primitive(335, 55, 0);
  primitive(530, 63, 0);
  primitive(408, 84, 0);
  primitive(531, 42, 0);
  primitive(532, 80, 0);
  primitive(533, 66, 0);
  primitive(534, 96, 0);
  primitive(535, 0, 256);
  hash[2107].rh = 535;
  eqtb[2620] = eqtb[curval-1];
  primitive(536, 98, 0);
  primitive(537, 109, 0);
  primitive(407, 71, 0);
  primitive(352, 38, 0);
  primitive(538, 33, 0);
  primitive(539, 56, 0);
  primitive(540, 35, 0);   /*:265*/
  /*334:*/
  primitive(597, 13, 256);
  parloc = curval;
  partoken = parloc + 4095;   /*:334*/
  /*376:*/
  primitive(629, 104, 0);
  primitive(630, 104, 1);   /*:376*/
  /*384:*/
  primitive(631, 110, 0);
  primitive(632, 110, 1);
  primitive(633, 110, 2);
  primitive(634, 110, 3);
  primitive(635, 110, 4);   /*:384*/
  /*411:*/
  primitive(476, 89, 0);
  primitive(500, 89, 1);
  primitive(395, 89, 2);
  primitive(396, 89, 3);
  /*:411*/
  /*416:*/
  primitive(668, 79, 102);
  primitive(669, 79, 1);
  primitive(670, 82, 0);
  primitive(671, 82, 1);
  primitive(672, 83, 1);
  primitive(673, 83, 3);
  primitive(674, 83, 2);
  primitive(675, 70, 0);
  primitive(676, 70, 1);
  primitive(677, 70, 2);
  primitive(678, 70, 3);
  primitive(679, 70, 4);   /*:416*/
  /*468:*/
  primitive(735, 108, 0);
  primitive(736, 108, 1);
  primitive(737, 108, 2);
  primitive(738, 108, 3);
  primitive(739, 108, 4);
  primitive(740, 108, 5);
  /*:468*/
  /*487:*/
  primitive(757, 105, 0);
  primitive(758, 105, 1);
  primitive(759, 105, 2);
  primitive(760, 105, 3);
  primitive(761, 105, 4);
  primitive(762, 105, 5);
  primitive(763, 105, 6);
  primitive(764, 105, 7);
  primitive(765, 105, 8);
  primitive(766, 105, 9);
  primitive(767, 105, 10);
  primitive(768, 105, 11);
  primitive(769, 105, 12);
  primitive(770, 105, 13);
  primitive(771, 105, 14);
  primitive(772, 105, 15);
  primitive(773, 105, 16);
  /*:487*/
  /*491:*/
  primitive(774, 106, 2);
  hash[2104].rh = 774;
  eqtb[2617] = eqtb[curval-1];
  primitive(775, 106, 4);
  primitive(776, 106, 3);
  /*:491*/
  /*553:*/
  primitive(801, 87, 0);
  hash[2110].rh = 801;
  eqtb[2623] = eqtb[curval-1];   /*:553*/
  /*780:*/
  primitive(898, 4, 256);
  primitive(899, 5, 257);
  hash[2101].rh = 899;
  eqtb[2614] = eqtb[curval-1];
  primitive(900, 5, 258);
  hash[2105].rh = 901;
  hash[2106].rh = 901;
  eqtb[2619].hh.UU.U2.b0 = 9;
  eqtb[2619].hh.rh = 29989;
  eqtb[2619].hh.UU.U2.b1 = 1;
  eqtb[2618] = eqtb[2619];
  eqtb[2618].hh.UU.U2.b0 = 115;
  /*:780*/
  /*983:*/
  primitive(970, 81, 0);
  primitive(971, 81, 1);
  primitive(972, 81, 2);
  primitive(973, 81, 3);
  primitive(974, 81, 4);
  primitive(975, 81, 5);
  primitive(976, 81, 6);
  primitive(977, 81, 7);
  /*:983*/
  /*1052:*/
  primitive(1025, 14, 0);
  primitive(1026, 14, 1);
  /*:1052*/
  /*1058:*/
  primitive(1027, 26, 4);
  primitive(1028, 26, 0);
  primitive(1029, 26, 1);
  primitive(1030, 26, 2);
  primitive(1031, 26, 3);
  primitive(1032, 27, 4);
  primitive(1033, 27, 0);
  primitive(1034, 27, 1);
  primitive(1035, 27, 2);
  primitive(1036, 27, 3);
  primitive(336, 28, 5);
  primitive(340, 29, 1);
  primitive(342, 30, 99);
  /*:1058*/
  /*1071:*/
  primitive(1054, 21, 1);
  primitive(1055, 21, 0);
  primitive(1056, 22, 1);
  primitive(1057, 22, 0);
  primitive(409, 20, 0);
  primitive(1058, 20, 1);
  primitive(1059, 20, 2);
  primitive(965, 20, 3);
  primitive(1060, 20, 4);
  primitive(967, 20, 5);
  primitive(1061, 20, 106);
  primitive(1062, 31, 99);
  primitive(1063, 31, 100);
  primitive(1064, 31, 101);
  primitive(1065, 31, 102);   /*:1071*/
  /*1088:*/
  primitive(1080, 43, 1);
  primitive(1081, 43, 0);   /*:1088*/
  /*1107:*/
  primitive(1090, 25, 12);
  primitive(1091, 25, 11);
  primitive(1092, 25, 10);
  primitive(1093, 23, 0);
  primitive(1094, 23, 1);
  primitive(1095, 24, 0);
  primitive(1096, 24, 1);
  /*:1107*/
  /*1114:*/
  primitive(45, 47, 1);
  primitive(349, 47, 0);
  /*:1114*/
  /*1141:*/
  primitive(1127, 48, 0);
  primitive(1128, 48, 1);
  /*:1141*/
  /*1156:*/
  primitive(866, 50, 16);
  primitive(867, 50, 17);
  primitive(868, 50, 18);
  primitive(869, 50, 19);
  primitive(870, 50, 20);
  primitive(871, 50, 21);
  primitive(872, 50, 22);
  primitive(873, 50, 23);
  primitive(875, 50, 26);
  primitive(874, 50, 27);
  primitive(1129, 51, 0);
  primitive(878, 51, 1);
  primitive(879, 51, 2);
  /*:1156*/
  /*1169:*/
  primitive(861, 53, 0);
  primitive(862, 53, 2);
  primitive(863, 53, 4);
  primitive(864, 53, 6);
  /*:1169*/
  /*1178:*/
  primitive(1147, 52, 0);
  primitive(1148, 52, 1);
  primitive(1149, 52, 2);
  primitive(1150, 52, 3);
  primitive(1151, 52, 4);
  primitive(1152, 52, 5);   /*:1178*/
  /*1188:*/
  primitive(876, 49, 30);
  primitive(877, 49, 31);
  hash[2103].rh = 877;
  eqtb[2616] = eqtb[curval-1];
  /*:1188*/
  /*1208:*/
  primitive(1171, 93, 1);
  primitive(1172, 93, 2);
  primitive(1173, 93, 4);
  primitive(1174, 97, 0);
  primitive(1175, 97, 1);
  primitive(1176, 97, 2);
  primitive(1177, 97, 3);
  /*:1208*/
  /*1219:*/
  primitive(1191, 94, 0);
  primitive(1192, 94, 1);
  /*:1219*/
  /*1222:*/
  primitive(1193, 95, 0);
  primitive(1194, 95, 1);
  primitive(1195, 95, 2);
  primitive(1196, 95, 3);
  primitive(1197, 95, 4);
  primitive(1198, 95, 5);
  primitive(1199, 95, 6);
  /*:1222*/
  /*1230:*/
  primitive(415, 85, 3983);
  primitive(419, 85, 5007);
  primitive(416, 85, 4239);
  primitive(417, 85, 4495);
  primitive(418, 85, 4751);
  primitive(477, 85, 5574);
  primitive(412, 86, 3935);
  primitive(413, 86, 3951);
  primitive(414, 86, 3967);   /*:1230*/
  /*1250:*/
  primitive(941, 99, 0);
  primitive(953, 99, 1);   /*:1250*/
  /*1254:*/
  primitive(1217, 78, 0);
  primitive(1218, 78, 1);   /*:1254*/
  /*1262:*/
  primitive(274, 100, 0);
  primitive(275, 100, 1);
  primitive(276, 100, 2);
  primitive(1227, 100, 3);
  /*:1262*/
  /*1272:*/
  primitive(1228, 60, 1);
  primitive(1229, 60, 0);
  /*:1272*/
  /*1277:*/
  primitive(1230, 58, 0);
  primitive(1231, 58, 1);
  /*:1277*/
  /*1286:*/
  primitive(1237, 57, 4239);
  primitive(1238, 57, 4495);
  /*:1286*/
  /*1291:*/
  primitive(1239, 19, 0);
  primitive(1240, 19, 1);
  primitive(1241, 19, 2);
  primitive(1242, 19, 3);
  /*:1291*/
  /*1344:*/
  primitive(1285, 59, 0);
  primitive(594, 59, 1);
  writeloc = curval;
  primitive(1286, 59, 2);
  primitive(1287, 59, 3);
  primitive(1288, 59, 4);
  primitive(1289, 59, 5);   /*:1344*/
  nonewcontrolsequence = true;
}


/*:1336*/
/*1338:*/
/*procedure debughelp;label 888,10;var k,l,m,n:integer;
begin breakin(termin,true);while true do begin;printnl(1284);
break(termout);read(termin,m);
if m<0 then goto 10 else if m=0 then begin goto 888;888:m:=0;
['BREAKPOINT']end else begin read(termin,n);
case m of[1339:]1:printword(mem[n]);2:printint(mem[n].hh.lh);
3:printint(mem[n].hh.rh);4:printword(eqtb[n]);5:printword(fontinfo[n]);
6:printword(savestack[n]);7:showbox(n);8:begin breadthmax:=10000;
depththreshold:=poolsize-poolptr-10;shownodelist(n);end;
9:showtokenlist(n,0,1000);10:slowprint(n);11:checkmem(n>0);
12:searchmem(n);13:begin read(termin,l);printcmdchr(n,l);end;
14:for k:=0 to n do print(buffer[k]);15:begin fontinshortdisplay:=0;
shortdisplay(n);end;16:panicking:=not panicking;
[:1339]otherwise:print(63)end;end;end;10:end;*/
/*:1338*/
/*:1330*/
/*1332:*/
int main(int argc, Char **argv)
{
  Char TEMP = 'T';

  PASCAL_MAIN(argc, argv);
  if (setjmp(_JL9998))
    goto _L9998;
  if (setjmp(_JL9999))
    goto _L9999;
  fmtfile.f = NULL;
/* p2c: tex.p: Note: Array of files writefile should be initialized [257] */
  *fmtfile.name = '\0';
  tfmfile.f = NULL;
  *tfmfile.name = '\0';
  dvifile.f = NULL;
  *dvifile.name = '\0';
  logfile.f = NULL;
/* p2c: tex.p: Note: Array of files inputfile should be initialized [257] */
/* p2c: tex.p: Note: Array of files readfile should be initialized [257] */
  *logfile.name = '\0';
  poolfile.f = NULL;
  *poolfile.name = '\0';
  termout.f = stdout;
  strncpy(termout.name, "stdout", sizeof(termout.name) - 1);
  termout.name[sizeof(termout.name) - 1] = '\0';
  termin.f = stdin;
  strncpy(termin.name, "stdin", sizeof(termin.name) - 1);
  termin.name[sizeof(termin.name) - 1] = '\0';
  history = 3;
  SETUPBUF(termout.f, Char);
  if (readyalready == 314159L)   /*14:*/
    goto _L1;
  bad = 0;
  if (halferrorline < 30 || halferrorline > errorline - 15)
    bad = 1;
  if (maxprintline < 60)
    bad = 2;
  if ((dvibufsize & 7) != 0)
    bad = 3;
  if (false)
    bad = 4;
  if (false)
    bad = 5;
  if (maxinopen >= 128)
    bad = 6;
  if (false)
    bad = 7;
  /*:14*/
  /*111:*/
  if (memmin != 0 || memmax != 30000)
    bad = 10;
  if (memmin > 0 || memmax < 30000)
    bad = 10;
  if (false)
    bad = 11;
  if (false)
    bad = 12;
  if (false)
    bad = 13;
  if (memmin < 0 || memmax >= 65535L || -memmin > 65536L)
    bad = 14;
  if (fontmax > 255)
    bad = 15;
  if (fontmax > 256)
    bad = 16;
  if (savesize > 65535L || maxstrings > 65535L)
    bad = 17;
  if (bufsize > 65535L)
    bad = 18;
  if (false)
    bad = 19;
  /*:111*/
  /*290:*/
  if (false)
    bad = 21;
  /*:290*/
  /*522:*/
  if (20 > filenamesize)
    bad = 31;
  /*:522*/
  /*1249:*/
  if (101070 < -memmin)
    bad = 41;
  /*:1249*/
  if (bad > 0) {
    fprintf(termout.f,
	    "Ouch---my internal constants have been clobbered!---case %ld\n",
	    bad);
    goto _L9999;
  }
  initialize();
  if (!getstringsstarted())
    goto _L9999;
  initprim();
  initstrptr = strptr;
  initpoolptr = poolptr;
  fixdateandtime();
  /* Force-load plain format from local plain.fmt to enable macros. */
  {
    memset(nameoffile, ' ', filenamesize);
    memcpy(nameoffile, "plain.fmt", 9);
    if (wopenin(&fmtfile)) {
      loadfmtfile();
      wclose(&fmtfile);
    }
  }
  readyalready = 314159L;
_L1:   /*55:*/
  selector = 17;
  tally = 0;
  termoffset = 0;
  fileoffset = 0;
  /*:55*/
  /*61:*/
/* p2c: tex.p, line 6096:
 * Warning: Char constant with more than one character [154] */
  fwrite(&TEMP, 1, 1, termout.f);
  if (formatident == 0)
    fprintf(termout.f, " (no format preloaded)\n");
  else {
    slowprint((long)formatident);
    println();
  }
  fflush(termout.f);
  P_ioresult = 0;
  /*:61*/
  /*528:*/
  jobname = 0;
  nameinprogress = false;
  logopened = false;
  /*:528*/
  /*533:*/
  outputfilename = 0;
  /*:533*/
  /*1337:*/
  /*331:*/
  inputptr = 0;
  maxinstack = 0;
  inopen = 0;
  openparens = 0;
  maxbufstack = 0;
  paramptr = 0;
  maxparamstack = 0;
  first = bufsize;
  do {
    buffer[first] = 0;
    first--;
  } while (first != 0);
  scannerstatus = 0;
  warningindex = 0;
  first = 1;
  curinput.statefield = 33;
  curinput.startfield = 1;
  curinput.indexfield = 0;
  line = 0;
  curinput.namefield = 0;
  forceeof = false;
  alignstate = 1000000L;
  if (!initterminal())
    goto _L9999;
  curinput.limitfield = last;
  first = last + 1;   /*:331*/
  if (formatident == 0 || buffer[curinput.locfield] == 38) {
    if (formatident != 0)
      initialize();
    if (!openfmtfile())
      goto _L9999;
    if (!loadfmtfile()) {
      wclose(&fmtfile);
      goto _L9999;
    }
    wclose(&fmtfile);
    while (curinput.locfield < curinput.limitfield &&
	   buffer[curinput.locfield] == 32)
      curinput.locfield++;
  }
  if ((unsigned long)eqtb[5310].int_ > 255)
    curinput.limitfield--;
  else
    buffer[curinput.limitfield] = eqtb[5310].int_;
  fixdateandtime();   /*765:*/
  magicoffset = strstart[892] - 144;   /*:765*/
  /*75:*/
  if (interaction == 0)
    selector = 16;
  else {
    selector = 17;
    /*:75*/
  }
  if (curinput.locfield < curinput.limitfield &&
      eqtb[buffer[curinput.locfield] + 3982].hh.rh != 0)
	/*:1337*/
	  startinput();
  history = 0;
  maincontrol();
  finalcleanup();
_L9998:
  closefilesandterminate();
_L9999:
  readyalready = 0;
  if (termin.f != NULL)
    fclose(termin.f);
  if (termout.f != NULL)
    fclose(termout.f);
  if (poolfile.f != NULL)
    fclose(poolfile.f);
  if (logfile.f != NULL)
    fclose(logfile.f);
  if (dvifile.f != NULL)
    fclose(dvifile.f);
  if (tfmfile.f != NULL)
    fclose(tfmfile.f);
  if (fmtfile.f != NULL)
    fclose(fmtfile.f);
  exit(EXIT_SUCCESS);
}  /*:1332*/



/* End. */
