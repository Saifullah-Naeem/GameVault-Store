-- MySQL dump 10.13  Distrib 8.0.36, for Linux (x86_64)
--
-- Host: 127.0.0.1    Database: PureGameStorefrontDB
-- ------------------------------------------------------
-- Server version	8.0.45-0ubuntu0.24.04.1

/*!40101 SET @OLD_CHARACTER_SET_CLIENT=@@CHARACTER_SET_CLIENT */;
/*!40101 SET @OLD_CHARACTER_SET_RESULTS=@@CHARACTER_SET_RESULTS */;
/*!40101 SET @OLD_COLLATION_CONNECTION=@@COLLATION_CONNECTION */;
/*!50503 SET NAMES utf8 */;
/*!40103 SET @OLD_TIME_ZONE=@@TIME_ZONE */;
/*!40103 SET TIME_ZONE='+00:00' */;
/*!40014 SET @OLD_UNIQUE_CHECKS=@@UNIQUE_CHECKS, UNIQUE_CHECKS=0 */;
/*!40014 SET @OLD_FOREIGN_KEY_CHECKS=@@FOREIGN_KEY_CHECKS, FOREIGN_KEY_CHECKS=0 */;
/*!40101 SET @OLD_SQL_MODE=@@SQL_MODE, SQL_MODE='NO_AUTO_VALUE_ON_ZERO' */;
/*!40111 SET @OLD_SQL_NOTES=@@SQL_NOTES, SQL_NOTES=0 */;

--
-- Table structure for table `Games`
--

DROP TABLE IF EXISTS `Games`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `Games` (
  `GameID` int NOT NULL AUTO_INCREMENT,
  `Title` varchar(100) NOT NULL,
  `Developer` varchar(100) DEFAULT NULL,
  `Publisher` varchar(100) DEFAULT NULL,
  `Genre` varchar(50) DEFAULT NULL,
  `BasePrice` decimal(10,2) NOT NULL,
  `ReleaseDate` date DEFAULT NULL,
  `SystemRequirements` varchar(255) DEFAULT NULL,
  `Description` text,
  `CoverImagePath` varchar(255) DEFAULT NULL,
  `Screenshot1Path` varchar(255) DEFAULT NULL,
  `Screenshot2Path` varchar(255) DEFAULT NULL,
  `Screenshot3Path` varchar(255) DEFAULT NULL,
  `Screenshot4Path` varchar(255) DEFAULT NULL,
  `MinRequirements` text,
  `RecRequirements` text,
  PRIMARY KEY (`GameID`)
) ENGINE=InnoDB AUTO_INCREMENT=14 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `Games`
--

LOCK TABLES `Games` WRITE;
/*!40000 ALTER TABLE `Games` DISABLE KEYS */;
INSERT INTO `Games` VALUES (1,'Kingdom Come: Deliverance','Warhorse Studios','Deep Silver','RPG',29.99,'2018-02-13','Intel Core i5-2500K, 8GB RAM, GTX 660','You’re Henry, the son of a blacksmith. Thrust into a raging civil war, you watch helplessly as invaders storm your village and slaughter your friends and family. Narrowly escaping the brutal attack, you grab your sword to fight back. Avenge the death of your parents and help repel the invading forces!\n\nBohemia – located in the heart of Europe, the region is rich in culture, silver, and sprawling castles. The death of its beloved ruler, Emperor Charles IV, has plunged the kingdom into dark times: war, corruption, and discord are tearing this jewel of the Holy Roman Empire apart.\n\nOne of Charles’ sons, Wenceslas, has inherited the crown. Unlike his father, Wenceslas is a naive, self-indulgent, unambitious monarch. His half-brother and King of Hungary, Sigismund the Red Fox, senses weakness in Wenceslas. Feigning good will, Sigismund travels to Bohemia and kidnaps his half-brother. With no king on the throne, Sigismund is now free to plunder Bohemia and seize its riches.\n\nIn the midst of this chaos, you’re Henry, the son of a blacksmith. Your peaceful life is shattered when a mercenary raid, ordered by King Sigismund himself, burns your village to the ground. By bittersweet fortune, you are one of the few survivors of this massacre.\n\nWithout a home, family, or future you end up in the service of Lord Radzig Kobyla, who is forming a resistance against the invasion. Fate drags you into this bloody conflict and shoves you into a raging civil war, where you help fight for the future of Bohemia.',':/Pictures/Games_FrontPage/KingdomCome.jpg',':/Pictures/Games_FrontPage/k1.jpg',':/Pictures/Games_FrontPage/k2.jpg',':/Pictures/Games_FrontPage/k3.jpg',':/Pictures/Games_FrontPage/k4.jpg','<b>OS:</b> Windows 7/8/10 64-bit<br><b>Processor:</b> Intel Core i5-2500K | AMD FX-8320<br><b>Memory:</b> 8 GB RAM<br><b>Graphics:</b> GTX 660 | Radeon HD 7870<br><b>Storage:</b> 70 GB','<b>OS:</b> Windows 10 64-bit<br><b>Processor:</b> Intel Core i7-3770 | AMD FX-8350<br><b>Memory:</b> 16 GB RAM<br><b>Graphics:</b> GTX 1060 | Radeon RX 580<br><b>Storage:</b> 70 GB'),(2,'Sekiro: Shadows Die Twice','FromSoftware','Activision','Action RPG',59.99,'2019-03-22','Ryzen 5 1400, 8GB RAM, RX 570','Winner of “Best of gamescom” and “Best Action Game” at gamescom 2018, Sekiro: Shadows Die Twice is the next adventure from developer FromSoftware, creators of Bloodborne and the Dark Souls series. Carve your own clever path to vengeance in an all-new adventure from developer FromSoftware, creators of the Dark Souls series.\n\nIn Sekiro: Shadows Die Twice you are the “one-armed wolf”, a disgraced and disfigured warrior rescued from the brink of death. Bound to protect a young lord who is the descendant of an ancient bloodline, you become the target of many vicious enemies, including the dangerous Ashina clan. When the young lord is captured, nothing will stop you on a perilous quest to regain your honor, not even death itself.\n\nExplore late 1500s Sengoku Japan, a brutal period of constant life and death conflict, as you come face to face with larger than life foes in a dark and twisted world. Unleash an arsenal of deadly prosthetic tools and powerful ninja abilities while you blend stealth, vertical traversal, and visceral head to head combat in a bloody confrontation.\n\nTake Revenge. Restore your honor. Kill Ingeniously.\n\n',':/Pictures/Games_FrontPage/Sekiro.jpg',':/Pictures/Games_FrontPage/s1.jpg',':/Pictures/Games_FrontPage/s2.jpg',':/Pictures/Games_FrontPage/s3.jpg',':/Pictures/Games_FrontPage/s4.jpg','<b>OS:</b> Windows 7/8/10 64-bit<br><b>Processor:</b> Intel Core i3-2100 | AMD FX-6300<br><b>Memory:</b> 4 GB RAM<br><b>Graphics:</b> GTX 760 | Radeon HD 7950<br><b>Storage:</b> 25 GB','<b>OS:</b> Windows 10 64-bit<br><b>Processor:</b> Intel Core i5-2500K | AMD Ryzen 5 1400<br><b>Memory:</b> 8 GB RAM<br><b>Graphics:</b> GTX 970 | Radeon RX 570<br><b>Storage:</b> 25 GB'),(5,'Crimson Desert','Pearl Abyss','Pearl Abyss','Action RPG',69.99,'2025-08-12','Ryzen 5 5600, 16GB RAM, RX 6600','Crimson Desert is an open-world action-adventure set on the continent of Pywel. Join Kliff on his journey to rebuild the Greymane faction and to save the land from a looming threat. From vast wilderness and cities to ruins and the mysterious Abyss, forge your path through battles and discovery.\nOn the continent of Pywel, the rival factions of Pailune maintained a tense balance. At Kliff’s side stood his steadfast Greymane comrades, but a devastating ambush in the deep of night by their sworn enemies the Black Bears leaves members of the Greymanes dead or scattered across the continent.\n\nKliff – having lost his family in all but name – is determined to reunite with the survivors and rebuild the faction. But on a journey where alliances are forged, dangers abound, and mysterious factions are uncovered, Kliff will meet those who seek to upend the very order of the continent and face a mission unlike any he has ever known.\n\n',':/Pictures/Games_FrontPage/Crimson.png',':/Pictures/Games_FrontPage/c1.jpg',':/Pictures/Games_FrontPage/c2.jpg',':/Pictures/Games_FrontPage/c3.jpg',':/Pictures/Games_FrontPage/c4.jpg','<b>OS:</b> Windows 10 64-bit<br><b>Processor:</b> Intel Core i5-6500 | AMD Ryzen 5 1600<br><b>Memory:</b> 16 GB RAM<br><b>Graphics:</b> GTX 1060 | Radeon RX 580<br><b>Storage:</b> 50 GB','<b>OS:</b> Windows 11 64-bit<br><b>Processor:</b> Intel Core i7-8700K | AMD Ryzen 5 5600<br><b>Memory:</b> 16 GB RAM<br><b>Graphics:</b> RTX 2060 | Radeon RX 6600<br><b>Storage:</b> 50 GB'),(6,'The Last of Us: Part I','Naughty Dog','PlayStation PC LLC','Action',59.99,'2023-03-28','Ryzen 5 1500X, 16GB RAM, RX 470','Experience the emotional storytelling and unforgettable characters in The Last of Us™, winner of over 200 Game of the Year awards.\nIn a ravaged civilization, where infected and hardened survivors run rampant, Joel, a weary protagonist, is hired to smuggle 14-year-old Ellie out of a military quarantine zone. However, what starts as a small job soon transforms into a brutal cross-country journey.\n\nIncludes the complete The Last of Us single-player story and celebrated prequel chapter, Left Behind, which explores the events that changed the lives of Ellie and her best friend Riley forever.',':/Pictures/Games_FrontPage/tlou.jpg',':/Pictures/Games_FrontPage/t1.jpg',':/Pictures/Games_FrontPage/t2.jpg',':/Pictures/Games_FrontPage/t3.jpg',':/Pictures/Games_FrontPage/t4.jpg','<b>OS:</b> Windows 10 64-bit<br><b>Processor:</b> Intel Core i7-4770K | AMD Ryzen 5 1500X<br><b>Memory:</b> 16 GB RAM<br><b>Graphics:</b> GTX 970 | Radeon RX 470<br><b>Storage:</b> 100 GB','<b>OS:</b> Windows 10 64-bit<br><b>Processor:</b> Intel Core i7-8700 | AMD Ryzen 5 3600X<br><b>Memory:</b> 16 GB RAM<br><b>Graphics:</b> RTX 2070 Super | Radeon RX 6600 XT<br><b>Storage:</b> 100 GB'),(7,'Life is Strange Remastered','Deck Nine','Square Enix','Story-Rich',39.99,'2022-02-01',NULL,'Experience the BAFTA award-winning story of Life is Strange now beautifully remastered with enhanced visuals and vastly improved animation using mocap technology.\n\nPlay as Max Caulfield, a photography senior who discovers she can rewind time while saving her best friend Chloe Price from a violent altercation.\n\nThe pair soon find themselves investigating the mysterious disappearance of fellow student Rachel Amber, uncovering a dark side to life in Arcadia Bay. Meanwhile, Max must quickly learn that changing the past can sometimes lead to a devastating future.\n\nREMASTERED EDITION:\nReturn to Arcadia Bay and experience two award-winning Life is Strange games like never before! Remastered visuals and animation breathe new life into the great cast of characters and gripping stories..',':/Pictures/Games_FrontPage/lis.jpg',':/Pictures/Games_FrontPage/l1.jpg',':/Pictures/Games_FrontPage/l2.jpg',':/Pictures/Games_FrontPage/l3.jpg',':/Pictures/Games_FrontPage/l4.jpg','<b>OS:</b> Windows 10 64-bit<br><b>Processor:</b> Intel Core i3-2100 | AMD Phenom II X4 945<br><b>Memory:</b> 4 GB RAM<br><b>Graphics:</b> GTX 650 | Radeon HD 7770','<b>OS:</b> Windows 10 64-bit<br><b>Processor:</b> Intel Core i5-3470 | AMD FX-8350<br><b>Memory:</b> 6 GB RAM<br><b>Graphics:</b> GTX 1060 | Radeon RX 590'),(8,'Cyberpunk 2077','CD PROJEKT RED','CD PROJEKT RED','RPG',59.99,'2020-12-10',NULL,'Cyberpunk 2077 is an open-world, action-adventure RPG set in the megalopolis of Night City, where you play as a cyberpunk mercenary wrapped up in a do-or-die fight for survival. Improved and featuring all-new free additional content, customize your character and playstyle as you take on jobs, build a reputation, and unlock upgrades. The relationships you forge and the choices you make will shape the story and the world around you. Legends are made here. What will yours be?\n\nCREATE YOUR OWN CYBERPUNK:\nBecome an urban outlaw equipped with cybernetic enhancements and build your legend on the streets of Night City.\n\nEXPLORE THE CITY OF THE FUTURE:\nNight City is packed to the brim with things to do, places to see, and people to meet. And itâ€™s up to you where to go, when to go, and how to get there.\n\nBUILD YOUR LEGEND:\nGo on daring adventures and build relationships with unforgettable characters whose fates are shaped by the choices you make.',':/Pictures/Games_FrontPage/Punk.jpg',':/Pictures/Games_FrontPage/p1.jpg',':/Pictures/Games_FrontPage/p2.jpg',':/Pictures/Games_FrontPage/p3.jpg',':/Pictures/Games_FrontPage/p4.jpg','<b>OS:</b> Windows 10 64-bit<br><b>Processor:</b> Core i7-6700 | Ryzen 5 1600<br><b>Memory:</b> 12 GB RAM<br><b>Graphics:</b> GTX 1060 6GB | Radeon RX 580','<b>OS:</b> Windows 10 64-bit<br><b>Processor:</b> Core i7-12700 | Ryzen 7 7800X3D<br><b>Memory:</b> 16 GB RAM<br><b>Graphics:</b> RTX 2060 SUPER | Radeon RX 5700 XT'),(9,'Hollow Knight','Team Cherry','Team Cherry','Metroidvania',14.99,'2017-02-24',NULL,'Hollow Knight is a classically styled 2D action adventure across a vast interconnected world. Explore twisting caverns, ancient cities and deadly wastes; battle tainted creatures and befriend bizarre bugs; and solve ancient mysteries at the kingdom’s heart.\n\nHollow Knight Expands with Free Content\n\nGodmaster – Take your place amongst the Gods. New Characters and Quest. New Boss Fights. Available Now!\n\nLifeblood – A Kingdom Upgraded! New Boss. Upgraded Bosses. Tweaks and Refinements across the whole game.\n\nThe Grimm Troupe – Light the Nightmare Lantern. Summon the Troupe. New Major Quest. New Boss Fights. New Charms. New Enemies. New Friends.',':/Pictures/Games_FrontPage/Hollow.jpg',':/Pictures/Games_FrontPage/h1.jpg',':/Pictures/Games_FrontPage/h2.jpg',':/Pictures/Games_FrontPage/h3.jpg',':/Pictures/Games_FrontPage/h4.jpg','<b>OS:</b> Windows 7<br><b>Processor:</b> Intel Core 2 Duo E8400<br><b>Memory:</b> 4 GB RAM<br><b>Graphics:</b> GeForce 9800GTX','<b>OS:</b> Windows 10<br><b>Processor:</b> Intel Core i5<br><b>Memory:</b> 8 GB RAM<br><b>Graphics:</b> GeForce GTX 560'),(10,'Ghost of Tsushima DIRECTOR\'S CUT','Sucker Punch','PlayStation PC LLC','Action-Adventure',59.99,'2024-05-16',NULL,'For the very first time on PC, play through Jin Sakai’s journey and discover the complete Ghost of Tsushima experience in this Director’s Cut.\nIn the late 13th century, the Mongol empire has laid waste to entire nations along their campaign to conquer the East. Tsushima Island is all that stands between mainland Japan and a massive Mongol invasion fleet led by the ruthless and cunning general, Khotun Khan.\n\nAs the island burns in the wake of the first wave of the Mongol assault, courageous samurai warrior Jin Sakai stands resolute. As one of the last surviving members of his clan, Jin is resolved to do whatever it takes, at any cost, to protect his people and reclaim his home. He must set aside the traditions that have shaped him as a warrior to forge a new path, the path of the Ghost, and wage an unconventional war for the freedom of Tsushima.',':/Pictures/Games_FrontPage/ghost.jpg',':/Pictures/Games_FrontPage/g1.jpg',':/Pictures/Games_FrontPage/g2.jpg',':/Pictures/Games_FrontPage/g3.jpg',':/Pictures/Games_FrontPage/g4.jpg','<b>OS:</b> Windows 10 64-bit<br><b>Processor:</b> Intel Core i3-7100 | AMD Ryzen 3 1200<br><b>Memory:</b> 8 GB RAM<br><b>Graphics:</b> GTX 960 | Radeon RX 5500 XT','<b>OS:</b> Windows 10 64-bit<br><b>Processor:</b> Intel Core i5-8600 | AMD Ryzen 5 3600<br><b>Memory:</b> 16 GB RAM<br><b>Graphics:</b> GTX 2060 | Radeon RX 5600 XT'),(11,'Dying Light','Techland','Techland','Survival Horror',29.99,'2015-01-27',NULL,'Get ready for a unique blend of open world and action survival horror with Dying Light: The Beast.\nYou are Kyle Crane. After being captured by the Baron and enduring his painful experiments for years, you escape. But now, a battle rages inside you: zombie DNA clashes with human, and you struggle to control the beast within. You want revenge… but first you must tame it. It’s your only option.\n\nOnce you enter the zombie-infested Castor Woods, every battle will be a fight for survival… especially when night falls.\n\nGame Features\n\nHALF BEAST, HALF SURVIVOR – Play as Kyle Crane, a hero with the DNA of both man and beast. Freely switch between two playstyles and face a fierce conflict that lead to the acceptance of the monster within.\nPRIMAL BRUTALITY – Push the brutality of Dying Light’s combat to the extreme. Crush skulls, rip heads off, and tear enemies in half as you constantly fight to control your evolving beastly powers.',':/Pictures/Games_FrontPage/Dying.jpg',':/Pictures/Games_FrontPage/d1.jpg',':/Pictures/Games_FrontPage/d2.jpg',':/Pictures/Games_FrontPage/d3.jpg',':/Pictures/Games_FrontPage/d4.jpg','<b>OS:</b> Windows 7/8/10 64-bit<br><b>Processor:</b> Intel Core i5-2500 | AMD FX-8320<br><b>Memory:</b> 4 GB RAM<br><b>Graphics:</b> GTX 560 | Radeon HD 6870','<b>OS:</b> Windows 7/8/10 64-bit<br><b>Processor:</b> Intel Core i5-4670K | AMD FX-8350<br><b>Memory:</b> 8 GB RAM<br><b>Graphics:</b> GTX 780 | Radeon R9 290'),(12,'Uncharted 4: A Thief\'s End','Naughty Dog','PlayStation PC LLC','Action-Adventure',49.99,'2022-10-19',NULL,'Lost Legacy\n\nUNCHARTED 4: A Thief’s End\nWinner of over 150 Game of the Year awards.\n\nSeveral years after his last adventure, retired fortune hunter Nathan Drake, is forced back into the world of thieves. Fate comes calling when Sam, Drake’s presumed dead brother, resurfaces seeking his help to save his own life and offering an adventure Drake can’t resist. Drake’s greatest adventure will test his physical limits, his resolve, and ultimately what he’s willing to sacrifice to save the ones he loves.\n\nOn the hunt for Captain Henry Avery’s long-lost treasure, Sam and Drake set off to find Libertalia, the pirate utopia deep in the forests of Madagascar – leading to a journey around the globe through jungle isles, far-flung cities, and snow capped peaks on the search for Avery’s fortune.\n\nA globe-trotting adventure with the largest and most detailed environments in the UNCHARTED franchise\nA more personal story for Nathan Drake, raising the stakes for the award-winning storytelling of Naughty Dog.\nFluid combat and traversal with the use of the grapple hook creates even more dynamic and thrilling action set pieces.',':/Pictures/Games_FrontPage/Uncharted.jpg',':/Pictures/Games_FrontPage/u1.jpg',':/Pictures/Games_FrontPage/u2.jpg',':/Pictures/Games_FrontPage/u3.jpg',':/Pictures/Games_FrontPage/u4.jpg','<b>OS:</b> Windows 10 64-bit<br><b>Processor:</b> Intel i5-4430 | AMD Ryzen 3 1200<br><b>Memory:</b> 8 GB RAM<br><b>Graphics:</b> NVIDIA GTX 960 (4 GB) | AMD Radeon R9 290X<br><b>Storage:</b> 126 GB SSD','<b>OS:</b> Windows 10 64-bit<br><b>Processor:</b> Intel i7-4770 | AMD Ryzen 5 1500X<br><b>Memory:</b> 16 GB RAM<br><b>Graphics:</b> NVIDIA GTX 1060 (6 GB) | AMD Radeon RX 570<br><b>Storage:</b> 126 GB SSD');
/*!40000 ALTER TABLE `Games` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `Reviews`
--

DROP TABLE IF EXISTS `Reviews`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `Reviews` (
  `ReviewID` int NOT NULL AUTO_INCREMENT,
  `GameID` int DEFAULT NULL,
  `UserID` int DEFAULT NULL,
  `IsRecommended` tinyint(1) NOT NULL,
  `ReviewText` text,
  `ReviewDate` datetime DEFAULT CURRENT_TIMESTAMP,
  PRIMARY KEY (`ReviewID`),
  KEY `GameID` (`GameID`),
  KEY `UserID` (`UserID`),
  CONSTRAINT `Reviews_ibfk_1` FOREIGN KEY (`GameID`) REFERENCES `Games` (`GameID`),
  CONSTRAINT `Reviews_ibfk_2` FOREIGN KEY (`UserID`) REFERENCES `Users` (`UserID`)
) ENGINE=InnoDB AUTO_INCREMENT=3 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `Reviews`
--

LOCK TABLES `Reviews` WRITE;
/*!40000 ALTER TABLE `Reviews` DISABLE KEYS */;
INSERT INTO `Reviews` VALUES (1,2,2,1,'Worth every penny, amazing gameplay loop.','2026-04-18 13:30:30'),(2,1,3,1,'Great RPG, though a bit clunky at first.','2026-04-18 13:30:30');
/*!40000 ALTER TABLE `Reviews` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `Shopping_Cart`
--

DROP TABLE IF EXISTS `Shopping_Cart`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `Shopping_Cart` (
  `CartID` int NOT NULL AUTO_INCREMENT,
  `UserID` int DEFAULT NULL,
  `GameID` int DEFAULT NULL,
  `AddedDate` datetime DEFAULT CURRENT_TIMESTAMP,
  PRIMARY KEY (`CartID`),
  KEY `UserID` (`UserID`),
  KEY `GameID` (`GameID`),
  CONSTRAINT `Shopping_Cart_ibfk_1` FOREIGN KEY (`UserID`) REFERENCES `Users` (`UserID`),
  CONSTRAINT `Shopping_Cart_ibfk_2` FOREIGN KEY (`GameID`) REFERENCES `Games` (`GameID`)
) ENGINE=InnoDB AUTO_INCREMENT=9 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `Shopping_Cart`
--

LOCK TABLES `Shopping_Cart` WRITE;
/*!40000 ALTER TABLE `Shopping_Cart` DISABLE KEYS */;
INSERT INTO `Shopping_Cart` VALUES (2,2,5,'2026-04-26 16:15:04');
/*!40000 ALTER TABLE `Shopping_Cart` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `Transactions`
--

DROP TABLE IF EXISTS `Transactions`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `Transactions` (
  `TransactionID` int NOT NULL AUTO_INCREMENT,
  `UserID` int DEFAULT NULL,
  `TotalAmount` decimal(10,2) NOT NULL,
  `PaymentMethod` varchar(50) DEFAULT NULL,
  `TransactionDate` datetime DEFAULT CURRENT_TIMESTAMP,
  PRIMARY KEY (`TransactionID`),
  KEY `UserID` (`UserID`),
  CONSTRAINT `Transactions_ibfk_1` FOREIGN KEY (`UserID`) REFERENCES `Users` (`UserID`)
) ENGINE=InnoDB AUTO_INCREMENT=34 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `Transactions`
--

LOCK TABLES `Transactions` WRITE;
/*!40000 ALTER TABLE `Transactions` DISABLE KEYS */;
INSERT INTO `Transactions` VALUES (1,2,29.99,'Steam Wallet','2026-04-18 13:30:29'),(2,3,29.99,'Credit Card','2026-04-18 13:30:29'),(3,2,69.99,'Wallet','2026-04-26 15:39:08'),(4,13,69.99,'Wallet','2026-04-26 17:57:50'),(5,13,59.99,'Wallet','2026-04-26 17:57:58'),(6,13,59.99,'Wallet','2026-04-26 17:58:00'),(7,13,59.99,'Wallet','2026-04-26 17:58:02'),(8,13,69.99,'Wallet','2026-04-26 17:59:48'),(9,13,59.99,'Wallet','2026-04-26 17:59:54'),(10,13,59.99,'Wallet','2026-04-26 17:59:57'),(11,13,59.99,'Wallet','2026-04-26 17:59:58'),(12,13,59.99,'Wallet','2026-04-26 18:10:00'),(13,13,69.99,'Wallet','2026-04-26 18:10:06'),(14,13,59.99,'Wallet','2026-04-26 18:18:58'),(15,13,59.99,'Wallet','2026-04-26 18:19:00'),(16,13,59.99,'Wallet','2026-04-26 18:19:01'),(17,13,59.99,'Wallet','2026-04-26 18:20:51'),(18,13,29.99,'Wallet','2026-04-26 18:24:10'),(19,13,29.99,'Wallet','2026-04-26 18:24:12'),(20,13,69.99,'Wallet','2026-04-26 18:24:42'),(21,13,59.99,'Wallet','2026-04-26 19:05:59'),(22,13,59.99,'Wallet','2026-04-26 19:06:05'),(23,13,29.99,'Wallet','2026-04-26 19:16:58'),(24,13,29.99,'Wallet','2026-04-26 19:18:01'),(25,13,14.99,'Wallet','2026-04-26 19:18:18'),(26,13,14.99,'Wallet','2026-04-26 19:18:19'),(27,13,14.99,'Wallet','2026-04-26 19:18:20'),(28,13,14.99,'Wallet','2026-04-26 19:18:21'),(29,13,14.99,'Wallet','2026-04-26 19:18:23'),(30,13,59.99,'Wallet','2026-04-26 20:07:39');
/*!40000 ALTER TABLE `Transactions` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `User_Licenses`
--

DROP TABLE IF EXISTS `User_Licenses`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `User_Licenses` (
  `LicenseID` int NOT NULL AUTO_INCREMENT,
  `UserID` int DEFAULT NULL,
  `GameID` int DEFAULT NULL,
  `PurchaseDate` date DEFAULT NULL,
  PRIMARY KEY (`LicenseID`),
  UNIQUE KEY `UserID` (`UserID`,`GameID`),
  KEY `GameID` (`GameID`),
  CONSTRAINT `User_Licenses_ibfk_1` FOREIGN KEY (`UserID`) REFERENCES `Users` (`UserID`),
  CONSTRAINT `User_Licenses_ibfk_2` FOREIGN KEY (`GameID`) REFERENCES `Games` (`GameID`)
) ENGINE=InnoDB AUTO_INCREMENT=41 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `User_Licenses`
--

LOCK TABLES `User_Licenses` WRITE;
/*!40000 ALTER TABLE `User_Licenses` DISABLE KEYS */;
INSERT INTO `User_Licenses` VALUES (1,2,1,'2026-03-15'),(2,2,2,'2026-03-20'),(3,3,1,'2026-04-01'),(8,2,5,'2026-04-26'),(9,13,5,'2026-04-26'),(10,13,2,'2026-04-26'),(14,13,6,'2026-04-26'),(23,13,1,'2026-04-26'),(30,13,9,'2026-04-26'),(35,13,10,'2026-04-26');
/*!40000 ALTER TABLE `User_Licenses` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `Users`
--

DROP TABLE IF EXISTS `Users`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `Users` (
  `UserID` int NOT NULL AUTO_INCREMENT,
  `Username` varchar(50) NOT NULL,
  `PasswordHash` varchar(255) NOT NULL,
  `Role` varchar(20) DEFAULT 'User',
  `WalletBalance` decimal(10,2) DEFAULT '0.00',
  `AccountCreated` datetime DEFAULT CURRENT_TIMESTAMP,
  PRIMARY KEY (`UserID`),
  UNIQUE KEY `Username` (`Username`)
) ENGINE=InnoDB AUTO_INCREMENT=17 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `Users`
--

LOCK TABLES `Users` WRITE;
/*!40000 ALTER TABLE `Users` DISABLE KEYS */;
INSERT INTO `Users` VALUES (1,'StoreAdmin','admin_hash_xyz','Admin',5000.00,'2026-04-18 13:30:29'),(2,'falcon@Falcon','user_hash_123','User',5000.00,'2026-04-18 13:30:29'),(3,'casual_buyer','user_hash_456','User',5000.00,'2026-04-18 13:30:29'),(13,'root','root','User',4395.21,'2026-04-26 16:42:48'),(14,'admin_root','admin','Admin',0.00,'2026-04-26 16:42:48'),(15,'root1','root1','User',0.00,'2026-04-26 18:30:20'),(16,'saif','saif','User',0.00,'2026-04-26 20:40:47');
/*!40000 ALTER TABLE `Users` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `Wishlist`
--

DROP TABLE IF EXISTS `Wishlist`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `Wishlist` (
  `WishlistID` int NOT NULL AUTO_INCREMENT,
  `UserID` int DEFAULT NULL,
  `GameID` int DEFAULT NULL,
  `AddedDate` datetime DEFAULT CURRENT_TIMESTAMP,
  PRIMARY KEY (`WishlistID`),
  KEY `UserID` (`UserID`),
  KEY `GameID` (`GameID`),
  CONSTRAINT `Wishlist_ibfk_1` FOREIGN KEY (`UserID`) REFERENCES `Users` (`UserID`),
  CONSTRAINT `Wishlist_ibfk_2` FOREIGN KEY (`GameID`) REFERENCES `Games` (`GameID`)
) ENGINE=InnoDB AUTO_INCREMENT=2 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `Wishlist`
--

LOCK TABLES `Wishlist` WRITE;
/*!40000 ALTER TABLE `Wishlist` DISABLE KEYS */;
INSERT INTO `Wishlist` VALUES (1,3,2,'2026-04-18 13:30:29');
/*!40000 ALTER TABLE `Wishlist` ENABLE KEYS */;
UNLOCK TABLES;
/*!40103 SET TIME_ZONE=@OLD_TIME_ZONE */;

/*!40101 SET SQL_MODE=@OLD_SQL_MODE */;
/*!40014 SET FOREIGN_KEY_CHECKS=@OLD_FOREIGN_KEY_CHECKS */;
/*!40014 SET UNIQUE_CHECKS=@OLD_UNIQUE_CHECKS */;
/*!40101 SET CHARACTER_SET_CLIENT=@OLD_CHARACTER_SET_CLIENT */;
/*!40101 SET CHARACTER_SET_RESULTS=@OLD_CHARACTER_SET_RESULTS */;
/*!40101 SET COLLATION_CONNECTION=@OLD_COLLATION_CONNECTION */;
/*!40111 SET SQL_NOTES=@OLD_SQL_NOTES */;

-- Dump completed on 2026-05-01 20:09:44
