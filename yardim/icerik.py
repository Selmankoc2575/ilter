# (ad, renk, bayrak: 1 ritim 2 nefes ritmi, [(resim, metin)])
K=(226,48,58);M=(60,120,220);T=(240,130,40);Y=(30,160,120);R=(130,90,200)
KONU=[
("Önce bunu yap",K,0,[
("guvenlik","Önce kendini koru. Trafik, elektrik, yangın, gaz var mı bak. Tehlike varsa yaklaşma."),
("bilinc","Omuzlarına dokun, yüksek sesle sor: İyi misin? Cevap yoksa bilinci kapalıdır."),
("ara112","112'yi ara ya da birine arat. Yerini, ne olduğunu ve kaç kişi olduğunu söyle. Onlar kapat demeden kapatma."),
("basgeri","Bir elin alında, iki parmağın çenede. Başı geriye it, çeneyi yukarı kaldır. Hava yolu açılır."),
("bakdinle","En çok 10 saniye bak, dinle, hisset. Göğüs normal inip kalkıyor mu? Ara sıra iç çekme nefes sayılmaz."),
("derlen3","Normal nefes alıyorsa yan yatır (Derlenme pozisyonu). Nefes almıyorsa hemen kalp masajına başla."),
]),
("Kalp masajı: yetişkin",K,1,[
("ara112","Cevap yok ve normal nefes yok: 112'yi ara, hoparlörü aç. Yakında OED varsa getirt."),
("elyeri","Sert zemine sırtüstü yatır. Elinin topuğunu göğsün ortasına, kemiğin alt yarısına koy. Öbür elini üstüne kenetle."),
("masaj","Kolların dümdüz. 5-6 cm bastır, her seferinde tam bırak. Hız dakikada 100-120. Ritim tuşu sana tempo verir."),
("nefes","Eğitimin varsa 30 basıdan sonra 2 nefes ver. Eğitimin yoksa hiç durmadan yalnızca bas."),
("oed","OED gelince aç ve sesli komutları uygula. Şok verirken kimse dokunmasın. Şoktan sonra hemen basmaya dön."),
("masaj","112 gelene ya da kişi normal nefes alana kadar bırakma. Yorulursan 2 dakikada bir yer değiştirin."),
]),
("Kalp masajı: çocuk",K,1,[
("bilinc","Cevap var mı, nefes var mı bak (en çok 10 saniye). Yoksa yardım çağır, 112'yi hoparlörden ara."),
("cocukmasaj","Göğsün ortasına tek ya da çift elle bas: yaklaşık 5 cm, göğsün üçte biri kadar. Dakikada 100-120."),
("nefes","30 bası, 2 nefes. İki kişiyseniz 15 bası, 2 nefes. Her nefes 1 saniye, göğsün kalktığını gör."),
("oed","OED varsa kullan. Çocuk pedi yoksa yetişkin pedi olur, pedler birbirine değmesin."),
("masaj","2 dakikada bir kontrol et. Nefes alırsa yan yatır, yanından ayrılma."),
]),
("Kalp masajı: bebek",K,1,[
("ara112","1 yaşından küçükler için. Ayağının altına dokun, seslen. Tepki ve nefes yoksa yardım çağır, 112'yi hoparlörden ara."),
("bebekmasaj","İki parmağını meme çizgisinin ortasına koy. Yaklaşık 4 cm bastır, göğsün üçte biri. Dakikada 100-120."),
("nefes","30 bası, 2 nefes. Ağzınla bebeğin ağzını ve burnunu birlikte kapat, yavaşça üfle. Göğüs kalksın yeter."),
("ara112","Yardım gelene ya da bebek nefes alana kadar sürdür. 2 dakikada bir kontrol et."),
]),
("Boğaza bir şey kaçtı",K,0,[
("tikandi","Konuşabiliyor ya da öksürüyorsa dokunma, öksürmesini söyle. Sırtına vurma."),
("sirt5","Konuşamıyor, nefes alamıyorsa: öne eğ, kürek kemiklerinin arasına elinin topuğuyla 5 kez sertçe vur."),
("karin5","Çıkmadıysa arkasına geç. Yumruğunu göbeğin üstüne koy, öbür elinle tut, içe ve yukarı 5 kez çek."),
("ara112","5 sırt, 5 karın diye değiştirerek sürdür. 112'yi arat. Hamilede karın yerine göğüs ortasına bastır."),
("masaj","Bilincini kaybederse yere yatır, 112'yi ara, kalp masajına başla. Görmediğin cismi parmakla arama."),
]),
("Bebek tıkandı",K,0,[
("bebeksirt","1 yaş altı: yüzüstü ön koluna yatır, başı aşağıda ve destekli. Kürek kemikleri arasına 5 kez vur."),
("bebekgogus","Çıkmadıysa sırtüstü çevir, baş yine aşağıda. İki parmakla göğsün ortasına 5 kez bastır. Karnına basma."),
("ara112","5 sırt, 5 göğüs diye sürdür, 112'yi arat. Bebek tepkisizleşirse bebek kalp masajına başla."),
]),
("Derlenme pozisyonu",Y,0,[
("bakdinle","Bilinci kapalı ama normal nefes alan kişi için. Düşme ya da kaza varsa çevirme, başını sabit tut."),
("derlen1","Yanına diz çök. Sana yakın kolunu yana, dik açıyla aç. Uzak elini yanağının altına getir, orada tut."),
("derlen2","Uzak dizini bük, ayağı yerde kalsın. Dizinden tutup kendine doğru çevir."),
("derlen3","Üst dizi dik açıda bırak. Başını hafif geriye al, ağzı yere baksın. Böylece kusarsa boğulmaz."),
("ara112","112'yi ara. Yanından ayrılma, nefesini sürekli izle. Durursa kalp masajına başla."),
]),
("Kanama",K,0,[
("kanbasi","Temiz bez koy, elinle sıkıca bastır. Bez ıslanırsa kaldırma, üstüne yenisini koy. Eldiven varsa tak."),
("sargi","Kanama azalınca sıkıca sar. Parmaklar morarıyor ya da uyuşuyorsa biraz gevşet. Batan cismi çıkarma."),
("turnike","Kol ya da bacakta bastırmakla durmayan, hayati kanamada: yaranın üstünden turnike. Saatini yaz, sakın gevşetme."),
("bacakkaldir","Yatır, üstünü ört, sıcak tut. Yiyecek ve içecek verme. 112'yi ara."),
]),
("Burun kanaması",K,0,[
("burun","Oturt, başını hafif öne eğ. Burun kanatlarını 10-15 dakika hiç bırakmadan sık. Ağızdan nefes alsın."),
("ara112","15 dakikada durmazsa, darbe sonrasıysa ya da kan sulandırıcı kullanıyorsa 112'yi ara. Başı geriye yatırma."),
]),
("Yanık",T,0,[
("yaniksu","Hemen akan serin suyun altında 20 dakika tut. Buzlu su olmasın. Küçük çocuğu üşütmemeye dikkat et."),
("yanikort","Yüzük, saat ve yapışmamış giysiyi şişmeden çıkar. Üstünü yapışmayan temiz örtüyle gevşekçe kapat."),
("yaniksurme","Buz, krem, yoğurt, diş macunu, salça sürme. Su dolu kabarcıkları patlatma."),
("kimyasal","Kimyasal yanıkta bulaşan giysiyi çıkar, bol akan suyla uzun süre yıka. Ürünün kutusunu sakla."),
("ara112","Avuç içinden büyükse, yüzde, elde, eklemde, kasıktaysa ya da kişi çocuksa 112'yi ara."),
]),
("Kırık, çıkık, burkulma",M,0,[
("atel","Kırık sanıyorsan öyle davran: oynatma, düzeltmeye çalışma. Olduğu gibi tahta ya da kartonla sabitle."),
("kolaski","Kol için üçgen bez ya da ceketin eteğiyle askı yap. El dirsekten biraz yukarıda dursun."),
("ayaksar","Burkulmada üstüne basma. Beze sarılı buzu 20 dakika koy, bandajla sar, yükseğe kaldır."),
("ara112","Kemik görünüyorsa, bacak ya da kalçaysa, parmaklar soğuk ve morsa 112'yi ara. Yiyecek, içecek verme."),
]),
("Baş, boyun, sırt darbesi",M,0,[
("omurga","Yüksekten düşme, trafik kazası, suya atlama: kıpırdatma. Başını iki elinle olduğu gibi sabit tut."),
("ara112","112'yi ara. Kusma, uyuklama, şaşkınlık, kol bacak uyuşması, kulaktan sıvı gelmesi tehlike işaretidir."),
("bakdinle","Nefesini izle. Nefes durursa kalp masajı her şeyden önce gelir."),
]),
("Bayılma",Y,0,[
("bacakkaldir","Sırtüstü yatır, bacaklarını 30 cm kaldır. Sıkı giysiyi gevşet, pencereyi aç."),
("bakdinle","Nefesine bak. 1-2 dakikada kendine gelmezse 112'yi ara ve yan yatır."),
("seker","Kendine gelince hemen kaldırma, önce oturt. Tokat atma, su dökme, kolonya koklatma."),
]),
("Kalp krizi",K,0,[
("kalp","Göğüste baskı, kola ya da çeneye yayılan ağrı, soğuk ter, nefes darlığı: hemen 112. Yarı oturur dinlendir."),
("ara112","Yürütme, araba kullandırma. Doktorunun verdiği kalp ilacı varsa almasına yardım et. 112 ne derse onu yap."),
("masaj","Yanından ayrılma. Bilinci kapanır ve nefesi durursa kalp masajına başla."),
]),
("Felç (inme)",K,0,[
("inme","Gülmesini, iki kolunu kaldırmasını, bir cümle söylemesini iste. Biri bile bozuksa hemen 112."),
("ara112","Belirtinin başladığı saati söyle. Tedavi saatlerle yarışır. Geçse bile hastaneye gitmeli."),
("derlen3","Yiyecek, içecek, ilaç verme. Uyuklarsa yan yatır, nefesini izle."),
]),
("Nöbet (sara)",R,0,[
("nobet","Çevresindeki sert eşyayı uzaklaştır, başının altına yumuşak bir şey koy. Saate bak, süreyi tut."),
("nobetyok","Kollarını bacaklarını tutma. Ağzına kaşık, parmak, su, hiçbir şey sokma."),
("derlen3","Kasılma bitince yan yatır. Tam uyanana kadar yanında kal, sakin konuş."),
("ara112","5 dakikadan uzun sürerse, tekrarlarsa, ilk nöbetiyse, hamileyse ya da yaralandıysa 112."),
]),
("Şeker düşmesi",T,0,[
("seker","Titreme, terleme, şaşkınlık. Bilinci açıksa şeker, meyve suyu ya da şekerli su ver. Diyet içecek işe yaramaz."),
("yaniksu" if False else "seker","10-15 dakika bekle. Düzelmezse bir kez daha ver ve 112'yi ara."),
("derlen3","Bilinci kapalıysa ağzına bir şey koyma. Yan yatır, 112'yi ara."),
]),
("Zehirlenme",R,0,[
("zehir","114 Zehir Danışma'yı ara. Kişi kötüyse 112. Ne yuttuğunu, ne kadar ve ne zaman olduğunu söyle."),
("zehir","Kusturma, süt ya da yoğurt verme. Kutuyu, bitkiyi, mantarı ekibe göstermek için sakla."),
("derlen3","Bilinci kapalı ama nefes alıyorsa yan yatır ve izle."),
]),
("Gaz ve duman",R,0,[
("duman","Soba, şofben, yangın: önce kendini koru. Güvenliyse kapıyı pencereyi aç, kişiyi temiz havaya çıkar."),
("ara112","112'yi ara. Gaz kokusunda ışığa, düğmeye, telefona içeride dokunma. Dumanlı yere girme, ekibi bekle."),
("bakdinle","Nefesine bak. Nefes varsa yan yatır, yoksa kalp masajı. İyi görünse bile hastaneye gitmeli."),
]),
("Elektrik çarpması",T,0,[
("elektrik","Önce akımı kes: şalter ya da fiş. Akım kesilmeden kişiye dokunma, sen de çarpılırsın."),
("elektrik","Kesemiyorsan kuru tahta gibi iletmeyen bir şeyle kabloyu ayır. Yüksek gerilim telinden en az 20 metre uzak dur."),
("ara112","112'yi ara. Nefes yoksa kalp masajı. Küçük görünse bile hastaneye gitmeli, içte yanık olabilir."),
]),
("Suda boğulma",M,1,[
("sudahalat","Suya atlama. İp, can simidi, dal uzat. 112'yi arat."),
("nefes5","Çıkınca nefesine bak. Nefes yoksa önce 5 nefes ver, sonra 30 bası 2 nefes diye sürdür."),
("derlen3","Nefes alıyorsa yan yatır, ıslak giysiyi çıkar, ört. Karnına basıp su çıkarmaya çalışma."),
]),
("Sıcak çarpması",T,0,[
("sicak","Serin, gölge yere al, fazla giysiyi çıkar. Bol serin suyla ıslat ve yelpazele. Hemen başla."),
("ara112","Bilinç bulanık, ten çok sıcak, kusma varsa 112. Serinletmeye ekip gelene kadar devam et."),
("seker","Yalnızca bilinci tam açıksa yudum yudum su ver."),
]),
("Donma ve üşüme",M,0,[
("donma","Sıcak yere al. Islak giysiyi çıkar, kuruyla sar. Bilinci açıksa ılık, tatlı içecek ver. Alkol verme."),
("donma","Donan yeri ovma, karla sürtme, ateşe ya da sobaya tutma. Yeniden donacaksa çözdürme."),
("ara112","Titreme durduysa, uyukluyorsa ya da deri beyaz ve sertse 112'yi ara. Yavaş ve az hareket ettir."),
]),
("Arı, akrep, alerji",T,0,[
("ari","İğne görünüyorsa kart kenarıyla kazıyıp çıkar. Sabunlu suyla yıka, beze sarılı soğuk koy."),
("alerji","Yüzde dilde şişme, nefes darlığı, bayılma: 112. Kendi oto-enjektörü varsa uyluğun dışına uygulat."),
("ari","Akrepte sokulan yeri oynatma, 15 dakika soğuk koy. Çocuksa ya da ağrı yayılıyorsa 112."),
]),
("Yılan ısırığı",Y,0,[
("yilan","Uzaklaş, kişiyi yatır, sakinleştir. Isırılan yeri hiç oynatma. Yüzüğü, saati, dar giysiyi çıkar."),
("yilan","Kesme, emme, sıkıca bağlama, buz koyma. Yılanı yakalamaya çalışma."),
("ara112","112'yi ara. Yürütme, taşınarak gitsin. Yaranın üstünü temiz bezle gevşekçe kapat."),
]),
("Kene",Y,0,[
("kene","Çıplak elle dokunma. İnce cımbızla deriye en yakın yerden tut, bükmeden düz yukarı çek."),
("kene","Yağ, kolonya, sigara, ateş kullanma, ezme. Çıkaramıyorsan sağlık kuruluşuna git."),
("ara112","Yeri sabunla yıka, tarihi yaz. 10 gün içinde ateş, halsizlik, baş ağrısı olursa hemen hastaneye git."),
]),
("Kedi, köpek ısırığı",Y,0,[
("isirik","Bol su ve sabunla 10-15 dakika yıka. Kanıyorsa temiz bezle bastır, sonra kapat."),
("ara112","Aynı gün sağlık kuruluşuna git: kuduz ve tetanos aşısı gerekebilir. Çizik ve salya da önemlidir."),
]),
("Göze bir şey kaçtı",M,0,[
("goz","Ovma. Temiz suyla burun tarafından dışa doğru yıka. Göz kırpsın."),
("goz","Kimyasal sıçradıysa hemen başla, akan suyla en az 15-20 dakika yıka ve 112'yi ara."),
("ara112","Batan ya da çıkmayan cisme dokunma. İki gözü de kapat, sağlık kuruluşuna götür."),
]),
]
