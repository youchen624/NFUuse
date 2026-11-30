using prj41343131HW4.Models;
using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;
using System.Web;
using System.Web.Mvc;

namespace prj41343131HW4.Controllers
{
    public class ProfileController : Controller
    {
        Database1Entities db = new Database1Entities();

        // GET: Profile
        public ActionResult Index(string id)
        {
            if (string.IsNullOrEmpty(id))
            {
                if (Session["username"] == null) return RedirectToAction("Index", "Login");
                id = Session["username"].ToString();
            }
            users user = db.users.FirstOrDefault(u => u.username == id);
            if (user == null)
            {
                return HttpNotFound();
            }
            return View(user); // #BIG PROBLEM PWD LEAK!!!!
        }

        [HttpPost]
        [ValidateAntiForgeryToken]
        public ActionResult Index(string username, string password, string email, string avatar)
        {
            try
            {
                int userId = (int)Session["user_id"];
                users user = db.users.Find(userId);
                if (user == null)
                {
                    TempData["Message"] = "找不到該使用者資料！";
                    return RedirectToAction("Index", "Home");
                }

                user.username = username;
                if (!string.IsNullOrEmpty(password))
                {
                    user.password = password;
                }
                user.email = email;
                if (!string.IsNullOrEmpty(avatar))
                {
                    user.avatar = avatar;
                }

                db.SaveChanges();
                Session["username"] = user.username;
                TempData["Message"] = "個人資料更新成功！";

                return RedirectToAction("Index", new { id = user.username });
            }
            catch (Exception ex)
            {
                TempData["Message"] = "更新失敗：" + ex.Message;
                return RedirectToAction("Index", new { id = username });
            }
        }


        public ActionResult Avatar(Guid avatarId) {
            if (avatarId == null || avatarId == Guid.Empty)
            {
                return HttpNotFound();
            }
            string folderPath = Server.MapPath("~/Uploads");
            string[] files = Directory.GetFiles(folderPath, avatarId.ToString() + ".*");
            if (files.Length == 0)
            {
                return HttpNotFound();
            }
            string filePath = files[0];
            string contentType = MimeMapping.GetMimeMapping(filePath);
            return File(filePath, contentType);
        }
        [HttpPost]
        public JsonResult Avatar(HttpPostedFileBase photoFile)
        {
            if (photoFile != null && photoFile.ContentLength > 0)
            {
                string folderPath = Server.MapPath("~/Uploads");
                Directory.CreateDirectory(folderPath);

                Guid avatarGuid = Guid.NewGuid();
                string ext = Path.GetExtension(photoFile.FileName);
                string fileName = avatarGuid.ToString() + ext;
                string savePath = Path.Combine(folderPath, fileName);

                photoFile.SaveAs(savePath);

                return Json(new
                {
                    success = true,
                    path = avatarGuid.ToString()
                });
            }
            return Json(new { success = false });
        }
    }
}