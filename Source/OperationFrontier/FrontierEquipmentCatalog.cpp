#include "FrontierEquipmentCatalog.h"

namespace
{
    TArray<FFrontierWeaponDefinition> BuildWeapons()
    {
        TArray<FFrontierWeaponDefinition> A;
        auto Add = [&A](const TCHAR* Id, const TCHAR* Name, EFrontierWeaponClass Class, const TCHAR* Caliber, float Damage, float RPM, int32 Mag, float Reload, float Range, int32 Pen)
        {
            FFrontierWeaponDefinition D; D.Id=FName(Id); D.DisplayName=FText::FromString(Name); D.WeaponClass=Class; D.Caliber=FName(Caliber);
            D.Damage=Damage; D.RoundsPerMinute=RPM; D.MagazineCapacity=Mag; D.ReloadDuration=Reload; D.Range=Range; D.ArmorPenetration=Pen; A.Add(D);
        };
        Add(TEXT("AR_RANGER"),TEXT("Ranger 5.56"),EFrontierWeaponClass::AssaultRifle,TEXT("5.56x45"),34,700,30,2.2f,10000,3);
        Add(TEXT("AR_BASTION"),TEXT("Bastion 7.62"),EFrontierWeaponClass::AssaultRifle,TEXT("7.62x39"),40,600,30,2.5f,10000,4);
        Add(TEXT("AR_VANGUARD"),TEXT("Vanguard 5.45"),EFrontierWeaponClass::AssaultRifle,TEXT("5.45x39"),32,750,30,2.1f,9500,3);
        Add(TEXT("AR_SENTINEL"),TEXT("Sentinel Battle Rifle"),EFrontierWeaponClass::AssaultRifle,TEXT("7.62x51"),48,520,20,2.6f,12000,5);
        Add(TEXT("SMG_WASP"),TEXT("Wasp 9mm"),EFrontierWeaponClass::SMG,TEXT("9x19"),25,900,30,1.9f,5500,1);
        Add(TEXT("SMG_KITE"),TEXT("Kite .45"),EFrontierWeaponClass::SMG,TEXT(".45 ACP"),31,750,25,2.0f,5000,2);
        Add(TEXT("SMG_FALCON"),TEXT("Falcon PDW"),EFrontierWeaponClass::SMG,TEXT("4.6x30"),27,850,30,2.0f,6000,3);
        Add(TEXT("DMR_LONGBOW"),TEXT("Longbow DMR"),EFrontierWeaponClass::MarksmanRifle,TEXT("7.62x51"),58,300,20,2.7f,16000,5);
        Add(TEXT("DMR_SCOUT"),TEXT("Scout DMR"),EFrontierWeaponClass::MarksmanRifle,TEXT("6.5 Creedmoor"),62,260,10,2.8f,18000,5);
        Add(TEXT("SNIPER_ICE"),TEXT("Icefall Bolt Action"),EFrontierWeaponClass::SniperRifle,TEXT(".338 Lapua"),95,45,5,3.2f,25000,6);
        Add(TEXT("SNIPER_WATCH"),TEXT("Watchtower .308"),EFrontierWeaponClass::SniperRifle,TEXT("7.62x51"),82,55,5,3.0f,22000,5);
        Add(TEXT("SHOTGUN_BREACH"),TEXT("Breach 12G"),EFrontierWeaponClass::Shotgun,TEXT("12 Gauge"),18,90,8,2.8f,1800,1);
        Add(TEXT("SHOTGUN_RIOT"),TEXT("Riot Semi-Auto"),EFrontierWeaponClass::Shotgun,TEXT("12 Gauge"),15,180,8,2.6f,2000,1);
        Add(TEXT("LMG_ANVIL"),TEXT("Anvil LMG"),EFrontierWeaponClass::LMG,TEXT("5.56x45"),33,800,60,4.0f,11000,3);
        Add(TEXT("LMG_COLOSSUS"),TEXT("Colossus LMG"),EFrontierWeaponClass::LMG,TEXT("7.62x51"),46,650,50,4.4f,13000,4);
        Add(TEXT("PISTOL_SIDEKICK"),TEXT("Sidekick 9mm"),EFrontierWeaponClass::Pistol,TEXT("9x19"),28,420,17,1.5f,3500,2);
        Add(TEXT("PISTOL_MARSHAL"),TEXT("Marshal .45"),EFrontierWeaponClass::Pistol,TEXT(".45 ACP"),36,360,12,1.6f,3200,2);
        Add(TEXT("PISTOL_COMPACT"),TEXT("Compact 5.7"),EFrontierWeaponClass::Pistol,TEXT("5.7x28"),25,480,20,1.6f,3800,3);
        return A;
    }
    TArray<FFrontierArmorDefinition> BuildArmor()
    {
        TArray<FFrontierArmorDefinition> A;
        auto Add=[&A](const TCHAR* Id,const TCHAR* Name,EFrontierArmorSlot Slot,int32 Class,float Durability,float Reduction)
        { FFrontierArmorDefinition D; D.Id=FName(Id); D.DisplayName=FText::FromString(Name); D.Slot=Slot; D.ArmorClass=Class; D.MaxDurability=Durability; D.BaseDamageReduction=Reduction; A.Add(D); };
        Add(TEXT("HELMET_SCOUT"),TEXT("Scout Helmet"),EFrontierArmorSlot::Helmet,1,60,0.20f);
        Add(TEXT("HELMET_PATROL"),TEXT("Patrol Helmet"),EFrontierArmorSlot::Helmet,2,85,0.28f);
        Add(TEXT("HELMET_ASSAULT"),TEXT("Assault Helmet"),EFrontierArmorSlot::Helmet,3,110,0.35f);
        Add(TEXT("HELMET_GUARDIAN"),TEXT("Guardian Helmet"),EFrontierArmorSlot::Helmet,4,135,0.42f);
        Add(TEXT("HELMET_ELITE"),TEXT("Elite Helmet"),EFrontierArmorSlot::Helmet,5,160,0.48f);
        Add(TEXT("HELMET_FORTRESS"),TEXT("Fortress Helmet"),EFrontierArmorSlot::Helmet,6,185,0.55f);
        Add(TEXT("VEST_FIELD"),TEXT("Field Vest"),EFrontierArmorSlot::Vest,1,100,0.22f);
        Add(TEXT("VEST_TACTICAL"),TEXT("Tactical Vest"),EFrontierArmorSlot::Vest,2,130,0.30f);
        Add(TEXT("VEST_ASSAULT"),TEXT("Assault Plate Carrier"),EFrontierArmorSlot::Vest,3,160,0.38f);
        Add(TEXT("VEST_HEAVY"),TEXT("Heavy Plate Carrier"),EFrontierArmorSlot::Vest,4,190,0.46f);
        Add(TEXT("VEST_ELITE"),TEXT("Elite Composite Carrier"),EFrontierArmorSlot::Vest,5,220,0.54f);
        Add(TEXT("VEST_FORTRESS"),TEXT("Fortress Ceramic Carrier"),EFrontierArmorSlot::Vest,6,250,0.62f);
        return A;
    }
}

TArray<FFrontierWeaponDefinition> UFrontierEquipmentCatalog::GetWeapons() { static const TArray<FFrontierWeaponDefinition> Data=BuildWeapons(); return Data; }
bool UFrontierEquipmentCatalog::FindWeapon(FName Id,FFrontierWeaponDefinition& Out) { for(const auto& D:GetWeapons()) if(D.Id==Id){Out=D;return true;} return false; }
TArray<FFrontierArmorDefinition> UFrontierEquipmentCatalog::GetArmor() { static const TArray<FFrontierArmorDefinition> Data=BuildArmor(); return Data; }
bool UFrontierEquipmentCatalog::FindArmor(FName Id,FFrontierArmorDefinition& Out) { for(const auto& D:GetArmor()) if(D.Id==Id){Out=D;return true;} return false; }
TArray<FFrontierAttachmentDefinition> UFrontierEquipmentCatalog::GetAttachments()
{
    TArray<FFrontierAttachmentDefinition> A;
    auto Add=[&A](const TCHAR* Id,const TCHAR* Name,const TCHAR* Class,float Damage,float Recoil,float Spread){FFrontierAttachmentDefinition D;D.Id=FName(Id);D.DisplayName=FText::FromString(Name);D.CompatibleWeaponClass=FName(Class);D.DamageMultiplier=Damage;D.RecoilMultiplier=Recoil;D.AimSpreadMultiplier=Spread;A.Add(D);};
    Add(TEXT("OPTIC_RED_DOT"),TEXT("Reflex Sight"),TEXT("Any"),1,1,0.85f);
    Add(TEXT("OPTIC_4X"),TEXT("4x Combat Optic"),TEXT("Any"),1,1,0.75f);
    Add(TEXT("MUZZLE_SUPPRESSOR"),TEXT("Suppressor"),TEXT("Any"),1,1,1);
    Add(TEXT("GRIP_VERTICAL"),TEXT("Vertical Grip"),TEXT("Any"),1,0.82f,1);
    Add(TEXT("GRIP_ANGLED"),TEXT("Angled Grip"),TEXT("Any"),1,0.90f,0.95f);
    Add(TEXT("STOCK_RECOIL"),TEXT("Recoil Buffer Stock"),TEXT("Any"),1,0.88f,1);
    Add(TEXT("MAG_EXTENDED"),TEXT("Extended Magazine"),TEXT("Any"),1,1,1);
    Add(TEXT("LIGHT_TACTICAL"),TEXT("Tactical Light"),TEXT("Any"),1,1,1);
    return A;
}
TArray<FFrontierAmmoDefinition> UFrontierEquipmentCatalog::GetAmmo()
{
    TArray<FFrontierAmmoDefinition> A;
    auto Add=[&A](const TCHAR* Id,const TCHAR* Name,const TCHAR* Caliber,int32 Pen,int32 Tier,float Mult){FFrontierAmmoDefinition D;D.Id=FName(Id);D.DisplayName=FText::FromString(Name);D.Caliber=FName(Caliber);D.ArmorPenetration=Pen;D.AmmoTier=Tier;D.DamageMultiplier=Mult;A.Add(D);};
    Add(TEXT("AMMO_556_BALL"),TEXT("5.56 Standard"),TEXT("5.56x45"),2,2,1.0f);
    Add(TEXT("AMMO_556_AP"),TEXT("5.56 Armor Piercing"),TEXT("5.56x45"),4,4,0.90f);
    Add(TEXT("AMMO_762_BALL"),TEXT("7.62 Standard"),TEXT("7.62x39"),3,3,1.0f);
    Add(TEXT("AMMO_762_AP"),TEXT("7.62 Armor Piercing"),TEXT("7.62x39"),5,5,0.92f);
    Add(TEXT("AMMO_9MM_FMJ"),TEXT("9mm FMJ"),TEXT("9x19"),1,1,1.0f);
    Add(TEXT("AMMO_9MM_AP"),TEXT("9mm AP"),TEXT("9x19"),3,3,0.88f);
    Add(TEXT("AMMO_338_AP"),TEXT(".338 AP"),TEXT(".338 Lapua"),6,6,0.95f);
    Add(TEXT("AMMO_545_BALL"),TEXT("5.45 Standard"),TEXT("5.45x39"),2,2,1.0f);
    Add(TEXT("AMMO_545_AP"),TEXT("5.45 AP"),TEXT("5.45x39"),4,4,0.90f);
    Add(TEXT("AMMO_65_MATCH"),TEXT("6.5 Match"),TEXT("6.5 Creedmoor"),4,4,1.0f);
    Add(TEXT("AMMO_45_FMJ"),TEXT(".45 FMJ"),TEXT(".45 ACP"),1,1,1.0f);
    Add(TEXT("AMMO_45_AP"),TEXT(".45 AP"),TEXT(".45 ACP"),2,2,0.90f);
    Add(TEXT("AMMO_46_AP"),TEXT("4.6 AP"),TEXT("4.6x30"),3,3,0.90f);
    Add(TEXT("AMMO_308_MATCH"),TEXT(".308 Match"),TEXT("7.62x51"),4,4,1.0f);
    Add(TEXT("AMMO_12G_SLUG"),TEXT("12 Gauge Slug"),TEXT("12 Gauge"),2,2,1.15f);
    Add(TEXT("AMMO_57_FMJ"),TEXT("5.7 FMJ"),TEXT("5.7x28"),2,2,1.0f);
    Add(TEXT("AMMO_12G_BUCK"),TEXT("12 Gauge Buckshot"),TEXT("12 Gauge"),1,1,1.0f);
    return A;
}
