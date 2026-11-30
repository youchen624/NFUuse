using prj41343131HW4.Models;
using System;
using System.Data.Entity;
using System.Linq;
using System.Net;
using System.Web.Mvc;

namespace prj41343131HW4.Controllers
{
    public class AdminController : Controller
    {
        Database1Entities db = new Database1Entities();

        // 1. 列表 (GET: Admin)
        public ActionResult Index()
        {
            return View(db.users.ToList());
        }

        public ActionResult Create()
        {
            return View();
        }

        [HttpPost]
        [ValidateAntiForgeryToken]
        public ActionResult Create(users user)
        {
            try
            {
                if (ModelState.IsValid)
                {
                    //user.created_at = DateTime.Now;
                    db.users.Add(user);
                    db.SaveChanges();
                    TempData["Message"] = "新增成功！";
                    return RedirectToAction("Index");
                }
            }
            catch (Exception ex)
            {
                ModelState.AddModelError("", "新增失敗（帳號可能重複）：" + ex.Message);
            }
            return View(user);
        }

        // 3. 編輯畫面 (GET: Admin/Edit/5)
        public ActionResult Edit(int? id)
        {
            if (id == null) return new HttpStatusCodeResult(HttpStatusCode.BadRequest);

            users user = db.users.Find(id);
            if (user == null) return HttpNotFound();

            return View(user);
        }

        [HttpPost]
        [ValidateAntiForgeryToken]
        public ActionResult Edit(users user)
        {
            try
            {
                if (ModelState.IsValid)
                {
                    // 標記該物件為「已修改」，EF 會自動更新所有欄位
                    db.Entry(user).State = EntityState.Modified;
                    db.SaveChanges();
                    TempData["Message"] = "修改成功！";
                    return RedirectToAction("Index");
                }
            }
            catch (Exception ex)
            {
                ModelState.AddModelError("", "修改失敗：" + ex.Message);
            }
            return View(user);
        }

        public ActionResult Delete(int? id)
        {
            if (id == null) return new HttpStatusCodeResult(HttpStatusCode.BadRequest);

            users user = db.users.Find(id);
            if (user != null)
            {
                db.users.Remove(user);
                db.SaveChanges();
                TempData["Message"] = "已成功刪除使用者：" + user.username;
            }
            return RedirectToAction("Index");
        }
    }
}
