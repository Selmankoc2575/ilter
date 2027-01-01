// Pusula hesabi ve kayitli ayari. Kuzey ve dogu isaretleri eksen yonunu, montaj acisini ve sapmayi birlikte duzeltir.
namespace direction {
float norm(float a){while(a>180)a-=360;while(a<=-180)a+=360;return a;}
float wrap360(float a){a=norm(a);return a<0?a+360:a;}
struct Calibration {
 uint32_t tag;
 int32_t model,sign;
 float x,y,rx,ry,north;
 uint32_t sum;
} cfg={},trial={};
constexpr int offset=880;
static_assert(offset>=512+sizeof(Pref)&&offset+sizeof(cfg)<=E2END+1,"pusula EEPROM");
uint32_t checksum(const Calibration &v){
 uint32_t h=2166136261u;
 for(unsigned i=0;i<offsetof(Calibration,sum);i++)h=(h^((const uint8_t*)&v)[i])*16777619u;
 return h;
}
bool valid(){return cfg.tag==0x51494232&&cfg.model==diag::mag.addr&&cfg.sum==checksum(cfg)&&cfg.rx>30&&cfg.ry>30&&abs(cfg.sign)==1;}
void save(){
 trial.tag=0x51494232;trial.sum=checksum(trial);cfg=trial;
 for(unsigned i=0;i<sizeof(cfg);i++)eeprom_buffered_write_byte(offset+i,((uint8_t*)&cfg)[i]);
 flashYaz();
 for(unsigned i=0;i<sizeof(cfg);i++)if(eeprom_buffered_read_byte(offset+i)!=((uint8_t*)&cfg)[i])storageOK=false;
}
bool horizontal(){
 return diag::motion.state==diag::Live&&fabsf(diag::acc[2])>0.87f&&fabsf(diag::acc[2])<1.14f&&hypotf(diag::acc[0],diag::acc[1])<0.13f;
}
float raw(const Calibration &v){
 float x=(diag::field[0]-v.x)/v.rx,y=(diag::field[1]-v.y)/v.ry;
 float r=hypotf(x,y);
 if(r<0.62f||r>1.38f)return NAN;
 return atan2f(y,x)*57.29578f;
}
}
